"""Replay a real win using the packaged itch.io game in an offline iframe."""
from pathlib import Path
from zipfile import ZipFile

from playwright.sync_api import sync_playwright

# Seed 2 on Easy. Spaces roll, n declines luck or moves north.
WIN = ("ssyeen n n n n n n n eeeee n n n n n n n sness n n n n n n n"
       "nensnnesseeeee n n n n n n n n n snsssee n n n n n n n n n n ")


def run(browser, width, height, touch):
    """Cover keyboard and touch, check screen bounds, and reject network requests."""
    page = browser.new_page(viewport={"width": width, "height": height}, has_touch=touch)
    errors = []
    page.on("pageerror", lambda error: errors.append(str(error)))
    with ZipFile(Path(__file__).parents[1] / "build/Decay-web.zip") as archive:
        html = archive.read("index.html").decode()
    wrapper = ('<iframe sandbox="allow-scripts" allowfullscreen src="https://game.test/" '
               'style="position:fixed;inset:0;border:none;width:100%;height:100%"></iframe>')

    def serve(route):
        body = {"https://host.test/": wrapper, "https://game.test/": html}.get(route.request.url)
        if body is None:
            errors.append(route.request.url)
            route.abort()
        else:
            route.fulfill(content_type="text/html; charset=utf-8", body=body)

    page.route("**/*", serve)
    page.goto("https://host.test/")
    frame = page.frames[1]
    frame.wait_for_selector("#actions button", timeout=5000)
    frame.evaluate("document.fonts.ready")
    assert frame.evaluate("""() => [...document.fonts].some(
        font => font.family === 'Woodcut' && font.status === 'loaded')""")
    frame.evaluate("Module._beginGame(2)")
    frame.locator("body").evaluate("b => { b.tabIndex=-1; b.focus(); }")

    def state():
        return frame.locator("#game").get_attribute("data-scene")

    def bounds():
        size = frame.evaluate("[document.body.scrollWidth, document.body.scrollHeight]")
        assert size == [width, height], (state(), size, width, height)

    def send(key):
        if touch:
            frame.locator(f'#actions [data-key="{key}"]').tap(timeout=2000)
        else:
            page.keyboard.press("Space" if key == " " else key)

    bounds()
    assert not frame.locator("#art-mode").count()
    assert frame.locator("#land").evaluate("canvas => canvas.width") == 240 * 12
    if touch:
        frame.locator("#guide").tap()
    else:
        # A keyboard user can still activate a deliberately focused button.
        frame.locator("#quit").focus()
        page.keyboard.press("Tab")
        assert frame.evaluate("document.activeElement.id") == "guide"
        page.keyboard.press("Enter")
    assert state() == "help"
    assert "+1 skill, -4 stamina" in frame.locator("#message").inner_text()
    bounds()
    if not touch:
        frame.locator("#full").click()
        frame.wait_for_function("!!document.fullscreenElement", timeout=3000)
        page.keyboard.press("Space")
        assert state() == "title"
        assert frame.evaluate("!!document.fullscreenElement")
    else:
        send(" ")
    send("e")
    assert state() == "map"
    bounds()
    for direction in "nsew":
        button = frame.locator(f'#actions [data-key="{direction}"]')
        assert button.inner_text() == direction.upper()
        box = button.bounding_box()
        assert min(box["width"], box["height"]) >= 44
    assert frame.locator("nav").evaluate("nav => nav.getBoundingClientRect().right <= innerWidth")
    if touch:
        frame.locator("#restart").tap()
    else:
        page.keyboard.press("r")
    assert state() == "confirm"
    send("n")
    scale = frame.locator("#board .hero").bounding_box()["width"]
    periods = set()
    battle_colors = {}
    portrait_heights = {}
    saw_luck = False
    for step, key in enumerate(WIN):
        if not touch and step == 0:
            frame.locator('#actions [data-key="s"] kbd').click()
            assert frame.evaluate("!document.activeElement.matches('button')")
        elif not touch and step == WIN.index(" "):
            page.keyboard.press("Enter")
            assert frame.locator("#rolls").inner_text()
            assert frame.evaluate("!!document.fullscreenElement")
            frame.evaluate("document.exitFullscreen()")
        else:
            send(key)
        bounds()
        if step == 1:
            assert state() == "chest"
            assert frame.locator("#heading").inner_text() == "Magic Sword"
            art = frame.locator("#art")
            assert art.inner_text() == frame.evaluate("Module.frame.art")
            assert frame.evaluate("document.getElementById('art').dataset.closed === Module.frame.closedChest")
            reveal = art.locator("span")
            assert reveal.evaluate("e => getComputedStyle(e).animationName") == "uncover"
            reveal.evaluate("e => Promise.all(e.getAnimations().map(a => a.finished))")
            assert art.evaluate("e => getComputedStyle(e, '::before').visibility") == "hidden"
            page.emulate_media(reduced_motion="reduce")
            assert reveal.evaluate("e => e.getAnimations().length") == 0
            assert art.evaluate("e => getComputedStyle(e, '::before').content") == "none"
            page.emulate_media(reduced_motion="no-preference")
        elif step == 2:
            assert not frame.locator("#art[data-closed]").count()
        if state() == "battle":
            period = frame.locator("#game").get_attribute("data-period")
            night = period == "night"
            assert frame.locator("#art .eye").count() == (2 if night else 0)
            if period not in battle_colors:
                message = frame.locator("#message").inner_text()
                assert ("+1 skill, -4 stamina" in message) == night
                art = frame.locator("#art")
                # Center the whole drawing. Each row must start in the same column.
                assert art.evaluate("""el => {
                    const style = getComputedStyle(el);
                    return style.textAlign === 'left' && style.whiteSpace === 'pre';
                }""")
                portrait = art.bounding_box()
                stage = frame.locator("#stage").bounding_box()
                assert abs(portrait["x"] + portrait["width"]/2 - stage["x"] - stage["width"]/2) < 1
                portrait_heights[period] = portrait["height"]
                battle_colors[period] = frame.locator("#game").evaluate(
                    "game => getComputedStyle(game).backgroundImage")
                assert frame.locator("#clock .moon").is_visible() == night
                assert frame.evaluate("document.getElementById('art').textContent === Module.frame.art")
        if state() == "battle" and frame.locator('[data-key="y"]').count():
            assert "vs" in frame.locator("#rolls").inner_text()
            assert "2 damage" in frame.locator("#message").inner_text()
            assert "Spend 1 luck" in frame.locator("#risk").inner_text()
            saw_luck = True
        else:
            assert not frame.locator("#risk").is_visible()
        if state() == "map":
            tile = frame.locator("#board .hero").bounding_box()
            assert abs(tile["width"] - scale) < 0.1
            period = frame.locator("#game").get_attribute("data-period")
            if period == "night" and period not in periods:
                # The lamp and terrain share one gently animated property.
                assert frame.locator("#lamp").is_visible()
                opacity = """() => ['#flame', '#board canvas'].map(
                    id => getComputedStyle(document.querySelector(id)).opacity)"""
                flame, glow = frame.evaluate(opacity)
                assert flame == glow
                page.emulate_media(reduced_motion="reduce")
                assert frame.locator('#game').evaluate("e => getComputedStyle(e).animationName") == "none"
                assert frame.evaluate(opacity) == ["0.9", "0.9"]
                page.emulate_media(reduced_motion="no-preference")
            periods.add(period)
            assert frame.locator("#clock .sun").is_visible() == (period == "day")
            assert frame.locator("#clock .moon").is_visible() == (period == "night")
            assert frame.locator("#board canvas").count() == int(period == "night")
            assert frame.locator("#lamp").is_visible() == (period == "night")
            assert frame.locator("#change").inner_text().startswith(
                "Dusk in" if period == "day" else "Dawn in")
    assert saw_luck and periods == {"day", "night"}
    assert battle_colors["night"] != battle_colors["day"]
    assert portrait_heights["night"] == portrait_heights["day"]
    assert state() == "won", frame.locator("#status").inner_text()
    send("r")
    send("h")
    for _ in range(15):
        if state() == "lost":
            break
        if state() == "map":
            send("w" if touch else "ArrowLeft")
        else:
            send("n" if frame.locator('[data-key="n"]').count() else " ")
    assert state() == "lost"
    send("q")
    assert state() == "quit"
    send("r")
    assert state() == "title"
    # Seed 1 offers a Magic Wand, then a Magic Sword.
    frame.evaluate("Module._beginGame(1)")
    for key in "eeeyess":
        send(key)
    assert state() == "chest"
    bounds()
    assert frame.locator("#message").inner_text().startswith("Replace Magic Wand?")
    assert frame.locator("#detail .gain").all_text_contents() == ["(+5)"]
    assert frame.locator("#detail .loss").all_text_contents() == ["(-4)", "(-2)"]
    send("n")
    assert frame.locator("#gear").inner_text() == "Magic Wand"
    assert not errors, errors
    page.close()
    print(f"Passed {width}x{height} {'touch' if touch else 'keyboard'}")


if __name__ == "__main__":
    with sync_playwright() as pw:
        browser = pw.chromium.launch(channel="chrome", args=["--disable-gpu"])
        for dimensions in [(900,640,False), (390,760,True), (320,568,True)]:
            run(browser, *dimensions)
        browser.close()
