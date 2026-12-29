"""使用真实浏览器验证 HTML 复制、搜索、导航与手机目录。"""
from __future__ import annotations

import argparse
import hashlib
import os
import re
import subprocess
from pathlib import Path
import sys

from playwright.sync_api import sync_playwright, expect

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "support/tools"))
from generate_html import code_html, entry_cards, entry_id, load_entries


def check_toc_titles(page, expected):
    measured = page.locator(".toc-group").evaluate_all("""groups => {
        const wasOpen = groups.map(group => group.open);
        groups.forEach(group => group.open = true);
        const rows = [...document.querySelectorAll(".toc-links .entry-title")].map(title => {
            const range = document.createRange();
            range.selectNodeContents(title);
            return {
                title: title.textContent,
                tooltip: title.parentElement.title,
                lines: new Set([...range.getClientRects()].map(rect => rect.top)).size,
                clipped: title.scrollWidth > title.clientWidth,
                ellipsis: getComputedStyle(title).textOverflow === "ellipsis",
            };
        });
        groups.forEach((group, i) => group.open = wasOpen[i]);
        return rows;
    }""")
    assert [row["title"] for row in measured] == [entry.title for entry in expected]
    for row in measured:
        assert row["lines"] == 1 and row["ellipsis"] and row["tooltip"] == row["title"], row
    kd_tree = next(row for row in measured if row["title"] == "KD-tree：二维最近邻")
    assert not kd_tree["clipped"], kd_tree


def check_pdf_download(page, filename, *, touch=False):
    link = page.get_by_role("link", name="下载 PDF")
    expect(link).to_have_attribute("download", filename, timeout=60000)
    expect(link).to_be_in_viewport()
    target = link.evaluate("a => a.href")
    # 无 PDF 插件时，iframe 的 #navpanes=0 请求也会触发下载事件。
    with page.expect_download(predicate=lambda download: download.url == target) as saved:
        if touch:
            link.tap()
        else:
            link.click()
    download = saved.value
    assert download.suggested_filename == filename
    with download.path().open("rb") as stream:
        assert stream.read(5) == b"%PDF-"
        stream.seek(0)
        digest = hashlib.sha256(stream.read()).hexdigest()
    assert download.url.endswith(f"/pdf/{Path(filename).stem}-{digest[:16]}.pdf")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--url", default="http://127.0.0.1:8765/XCPC-Template/")
    parser.add_argument("--browser", help="可选的 Chromium 可执行文件")
    parser.add_argument("--isolated-fonts", action="store_true",
                        help="Linux 下仅允许 DejaVu 系统字体，验证页面不依赖本机 PDF 字体")
    parser.add_argument("--screenshots", type=Path, default=ROOT / "build/html-preview")
    args = parser.parse_args()
    args.screenshots.mkdir(parents=True, exist_ok=True)
    expected = load_entries()
    errors = []
    env = dict(os.environ)
    if args.isolated_fonts:
        config = args.screenshots.resolve() / "fonts.conf"
        config.write_text('<fontconfig><dir>/usr/share/fonts/truetype/dejavu</dir>'
                          f'<cachedir>{args.screenshots.resolve()}/font-cache</cachedir></fontconfig>')
        env["FONTCONFIG_FILE"] = str(config)
        for name in ("PingFang SC", "SimSun"):
            actual = subprocess.check_output(["fc-match", "-f", "%{family}", name], env=env, text=True)
            assert "DejaVu" in actual, actual
    with sync_playwright() as p:
        browser = p.chromium.launch(headless=True, executable_path=args.browser, env=env)
        context = browser.new_context(viewport={"width": 1440, "height": 1000},
                                      permissions=["clipboard-read", "clipboard-write"])
        context.set_default_timeout(60000)
        page = context.new_page()
        page.on("pageerror", lambda error: errors.append(str(error)))
        page.goto(args.url)
        page.evaluate("document.fonts.ready")
        check_toc_titles(page, expected)
        actual = page.locator(".entry code").all_text_contents()
        assert actual == [source for entry in expected for _, source, _ in entry_cards(entry)]
        assert page.locator(".entry[hidden] code span").count() == 0
        assert page.evaluate('document.fonts.check(\'14px "Maple Mono Web"\')')
        code = page.locator('.entry:not([hidden]) code')
        assert code.evaluate("el => [el, ...el.querySelectorAll('span')].every(node => getComputedStyle(node).fontStyle === 'normal')")
        for name in ("add", "sub", "solve", "main"):
            token = code.locator(".t-bold").filter(has_text=re.compile(f"^{name}$")).first
            expect(token).to_have_css("font-weight", "700")
        expect(code).to_have_css("font-weight", "400")
        expect(code).to_have_css("font-variant-ligatures", "common-ligatures contextual")
        # 使用真实高亮 HTML 验证连字，不能只检查 CSS 开关或替换源码字符。
        for operator in ("<=", ">=", "!=", "=="):
            sample = f"a {operator} b;"
            page.evaluate("html => { const pre = document.createElement('pre'); pre.id = 'ligature-probe'; "
                          "pre.style.cssText = 'position:fixed;top:80px;left:20px;z-index:100;width:max-content'; "
                          "pre.innerHTML = '<code>' + html + '</code>'; document.body.append(pre); }",
                          code_html(sample, "sample.cpp"))
            probe = page.locator("#ligature-probe")
            assert probe.locator("code").text_content() == sample
            enabled = probe.screenshot()
            probe.locator("code").evaluate("el => el.style.fontVariantLigatures = 'none'")
            disabled = probe.screenshot()
            assert enabled != disabled, f"{operator}: 连字未实际生效"
            probe.evaluate("el => el.remove()")
        print("PASS: <= >= != == ligatures change rendered pixels without changing source", flush=True)
        expect(page.locator('.entry:not([hidden]) pre')).to_have_css("background-color", "rgb(40, 44, 52)")
        expect(page.locator(".paper")).to_have_css("background-color", "rgb(255, 255, 255)")
        for role, color in (("keyword", "rgb(198, 120, 221)"), ("function", "rgb(97, 175, 239)"),
                            ("number", "rgb(209, 154, 102)"), ("string", "rgb(152, 195, 121)")):
            expect(code.locator(f".t-{role}").first).to_have_css("color", color)
        for path in ("support/tools/contest_main.cpp", "template/ds/树状数组.cpp",
                     "template/geometry/点与向量.cpp", "support/tools/linux_commands.txt",
                     "support/tools/stress/pai.sh"):
            entry = next(item for item in expected if item.path == path)
            page.evaluate("id => location.hash = id", entry_id(entry))
            article = page.locator(f'[data-path="{path}"]')
            expect(article).to_be_visible()
            for index, (_, source, _) in enumerate(entry_cards(entry)):
                code = article.locator("code").nth(index)
                assert code.text_content() == source
                assert code.locator("span").count() > 0
                assert page.locator(".entry[hidden] code[data-runs] span").count() == 0
                copy = article.locator(".copy-button").nth(index)
                if path == "support/tools/contest_main.cpp":
                    copy.press("Enter")
                    expect(copy).to_be_focused()
                else:
                    copy.click()
                expect(page.locator("#copy-status")).to_have_text(f"已复制：{entry.title}")
                assert page.evaluate("navigator.clipboard.readText()") == source
        for platform in ("linux", "windows"):
            page.evaluate("id => location.hash = id", f"support-tools-stress-stress_{platform}")
            expect(page).to_have_url(re.compile(r"#support-tools-stress-pai$"))
            expect(page.locator('.entry:not([hidden])')).to_have_attribute("data-path", "support/tools/stress/pai.sh")
        page.keyboard.press("/")
        expect(page.locator("#search")).to_be_focused()
        page.locator("#search").fill("动态规划")
        dp_group = page.locator(".toc-group").filter(has=page.locator("summary", has_text="动态规划"))
        expect(dp_group.locator("a:visible")).to_have_count(sum(e.chapter == "动态规划" for e in expected))
        page.locator("#search").fill("Fenwick")
        expect(page.locator('[data-entry="template-ds-树状数组"]')).to_be_visible()
        # 输入法确认候选词时不能提前跳转。
        before = page.url
        page.locator("#search").dispatch_event("keydown", {"key": "Enter", "isComposing": True})
        assert page.url == before
        page.keyboard.press("ArrowDown")
        expect(page.locator(".toc-links a:visible").first).to_be_focused()
        page.keyboard.press("ArrowDown")
        expect(page.locator(".toc-links a:visible").nth(1)).to_be_focused()
        page.keyboard.press("ArrowUp")
        page.keyboard.press("ArrowUp")
        expect(page.locator("#search")).to_be_focused()
        page.keyboard.press("Control+k")
        page.keyboard.insert_text("Dinic")
        expect(page.locator("#search")).to_have_value("Dinic")
        expect(page.locator('[data-entry="template-graph-最大流"]')).to_be_visible()
        page.locator("#search").fill("no-such-template-20261107")
        expect(page.locator(".empty-search")).to_be_visible()
        page.keyboard.press("Escape")
        expect(page.locator("#search")).to_have_value("")
        page.locator("#search").fill("树状数组")
        page.locator('[data-entry="template-ds-树状数组"]').click()
        page.locator('[data-entry="template-ds-二维树状数组"]').click()
        expect(page.locator('.entry:not([hidden])')).to_have_attribute("data-path", "template/ds/二维树状数组.cpp")
        page.go_back()
        expect(page.locator('.entry:not([hidden])')).to_have_attribute("data-path", "template/ds/树状数组.cpp")
        page.locator("#search").fill("")
        page.locator("#search").dispatch_event("input")
        page.screenshot(path=str(args.screenshots / "desktop.png"), full_page=True)
        if args.isolated_fonts:
            page.evaluate("document.fonts.ready")
            session = context.new_cdp_session(page)
            session.send("DOM.enable")
            session.send("CSS.enable")
            root = session.send("DOM.getDocument")["root"]["nodeId"]
            for selector, names in (
                ('.entry:not([hidden]) code', {"MapleMono-NF-CN-Regular", "MapleMono-NF-CN-Bold"}),
                ('.entry:not([hidden]) .t-bold', {"MapleMono-NF-CN-Bold"}),
            ):
                node = session.send("DOM.querySelector", {"nodeId": root, "selector": selector})["nodeId"]
                fonts = session.send("CSS.getPlatformFontsForNode", {"nodeId": node})["fonts"]
                actual_names = {font["postScriptName"] for font in fonts if font["glyphCount"]}
                assert names <= actual_names, (selector, actual_names)
                assert all(font["isCustomFont"] for font in fonts if font["glyphCount"])
                print(f"PASS: actual rendered fonts {selector}: {sorted(actual_names)}", flush=True)
            session.detach()
            # 标题和目录使用与主站一致的网络字体，不能退回本机中文字体。
            session = context.new_cdp_session(page)
            session.send("DOM.enable")
            session.send("CSS.enable")
            root = session.send("DOM.getDocument")["root"]["nodeId"]
            for selector in ('.entry:not([hidden]) h1', '.toc-heading h2',
                             'a[data-entry="template-ds-树状数组"]'):
                node = session.send("DOM.querySelector", {"nodeId": root, "selector": selector})["nodeId"]
                fonts = session.send("CSS.getPlatformFontsForNode", {"nodeId": node})["fonts"]
                names = {font["familyName"] for font in fonts if font["glyphCount"]}
                assert any("WenKai" in name for name in names), (selector, names)
                assert all(font["isCustomFont"] for font in fonts if font["glyphCount"]), (selector, fonts)
            session.detach()
            print("PASS: site UI fonts render without installed Chinese fonts", flush=True)
        # Clipboard API 被拒绝时，验证真实的旧接口复制，不只模拟返回成功。
        page.evaluate('() => { navigator.clipboard.writeText = () => Promise.reject(new Error("denied")); }')
        button = page.locator('.entry:not([hidden]) .copy-button')
        expect(button).to_be_enabled()
        button.click()
        expect(page.locator("#copy-status")).to_have_text("已复制：树状数组")
        source = next(item.source for item in expected if item.path == "template/ds/树状数组.cpp")
        assert page.evaluate("navigator.clipboard.readText()") == source
        expect(button).to_be_enabled(timeout=4000)
        page.evaluate("() => { document.execCommand = () => false; }")
        button.click()
        expect(page.locator("#copy-status")).to_have_text("自动复制失败，代码已选中，请手动复制。")
        # Selection 的展示文本会省略末尾换行；Range 应覆盖全部源码节点。
        assert page.evaluate("getSelection().getRangeAt(0).toString()") == source
        page.evaluate("id => location.hash = id", entry_id(expected[-1]))
        expect(page.locator(".toc-links a[aria-current]")).to_have_attribute("data-entry", entry_id(expected[-1]))
        expect(page.locator(".toc-links a[aria-current]")).to_be_in_viewport(ratio=1)
        expect(page.locator("#search")).to_be_in_viewport(ratio=1)
        print("PASS: desktop code, clipboard, search and history", flush=True)
        page.goto(args.url + "#template-ds-%E6%A0%91%E7%8A%B6%E6%95%B0%E7%BB%84")
        page.reload()
        expect(page.locator('.entry:not([hidden])')).to_have_count(1)
        expect(page.locator('.entry:not([hidden])')).to_have_attribute("data-path", "template/ds/树状数组.cpp")
        page.locator(".skip-link").focus()
        page.keyboard.press("Enter")
        expect(page.locator("#reader")).to_be_focused()
        expect(page.locator('.entry:not([hidden])')).to_have_attribute("data-path", "template/ds/树状数组.cpp")
        page.goto(args.url + "#oeis")
        page.wait_for_url("**/pdf.html#oeis", wait_until="domcontentloaded", timeout=60000)
        expect(page.locator("iframe")).to_have_attribute("src", re.compile(r"pdf/oeis-2up-[0-9a-f]{16}\.pdf#navpanes=0"))
        check_pdf_download(page, "oeis-2up.pdf")
        page.locator('.view-tabs a[href="./"]').click()
        expect(page.locator(".entry:not([hidden])")).to_have_count(1)
        context.close()
        for width in (320, 390, 768):
            mobile = browser.new_context(viewport={"width": width, "height": 844},
                                         is_mobile=True, has_touch=True,
                                         permissions=["clipboard-read", "clipboard-write"])
            mobile.set_default_timeout(60000)
            tab = mobile.new_page()
            tab.on("pageerror", lambda error: errors.append(str(error)))
            tab.goto(args.url)
            tab.evaluate("document.fonts.ready")
            assert tab.evaluate("document.documentElement.scrollWidth <= innerWidth")
            expect(tab.locator(".menu-button")).to_have_attribute("aria-expanded", "false")
            assert tab.locator(".topbar").evaluate("el => [...el.querySelectorAll('a,button')].filter(n => n.getBoundingClientRect().width).every(n => n.getBoundingClientRect().bottom <= el.getBoundingClientRect().bottom)")
            tab.locator(".menu-button").click()
            expect(tab.locator("#search")).to_be_focused()
            assert tab.locator("#reader").evaluate("el => el.inert")
            check_toc_titles(tab, expected)
            tab.locator("#search").fill("树状数组")
            if width == 390:
                tab.screenshot(path=str(args.screenshots / "mobile-menu.png"))
            tab.locator('[data-entry="template-ds-树状数组"]').click()
            expect(tab.locator(".menu-button")).to_have_attribute("aria-expanded", "false")
            article = tab.locator('.entry:not([hidden])')
            expect(article).to_have_attribute("data-path", "template/ds/树状数组.cpp")
            copy = article.get_by_role("button", name="复制代码：树状数组")
            expect(copy).to_be_in_viewport(ratio=1)
            assert not tab.locator("#reader").evaluate("el => el.inert")
            assert tab.evaluate("document.documentElement.scrollWidth <= innerWidth")
            if width < 500:
                assert article.locator("pre").evaluate("el => el.scrollWidth > el.clientWidth")
                article.locator("pre").evaluate("el => el.scrollLeft = 100")
                assert article.locator("pre").evaluate("el => el.scrollLeft > 0")
                article.locator("pre").evaluate("el => el.scrollLeft = 0")
            copy.click()
            assert tab.evaluate("navigator.clipboard.readText()") == source
            if width == 390:
                tab.screenshot(path=str(args.screenshots / "mobile.png"))
                tab.set_viewport_size({"width": 568, "height": 320})
                assert tab.evaluate("document.documentElement.scrollWidth <= innerWidth")
                assert article.locator("pre").evaluate("el => el.getBoundingClientRect().top <= innerHeight - 96")
                expect(tab.locator(".menu-button")).to_be_in_viewport(ratio=1)
                expect(tab.get_by_role("link", name="OEIS", exact=True)).to_be_in_viewport(ratio=1)
                tab.set_viewport_size({"width": width, "height": 844})
            tab.locator(".menu-button").click()
            tab.locator("#search").fill("")
            tab.keyboard.press("Escape")
            expect(tab.locator(".menu-button")).to_have_attribute("aria-expanded", "false")
            tab.evaluate("id => location.hash = id", entry_id(expected[-1]))
            expect(tab.locator(".toc-links a[aria-current]")).to_have_attribute("data-entry", entry_id(expected[-1]))
            tab.locator(".menu-button").click()
            expect(tab.locator(".toc-links a[aria-current]")).to_be_in_viewport(ratio=1)
            expect(tab.locator("#search")).to_be_in_viewport(ratio=1)
            tab.keyboard.press("Escape")
            tab.get_by_role("link", name="PDF", exact=True).tap()
            check_pdf_download(tab, "template.pdf", touch=True)
            tab.get_by_role("link", name="OEIS", exact=True).tap()
            check_pdf_download(tab, "oeis-2up.pdf", touch=True)
            mobile.close()
            print(f"PASS: {width}px mobile", flush=True)
        no_js = browser.new_context(java_script_enabled=False, viewport={"width": 1280, "height": 900})
        tab = no_js.new_page()
        tab.goto(args.url, wait_until="domcontentloaded", timeout=120000)
        assert tab.locator(".entry:visible").count() == len(expected)
        no_js.close()
        assert not errors, errors
        browser.close()
    print("PASS: exact code and real clipboard; fallback/failure; search/history; 320/390/768px mobile; no-JS reading")


if __name__ == "__main__":
    main()
