"use strict";

(() => {
  const entries = [...document.querySelectorAll(".entry")];
  entries[0].hidden = true;
  const links = [...document.querySelectorAll(".toc-links a")];
  const groups = [...document.querySelectorAll(".toc-group")];
  const byId = new Map(entries.map((entry, index) => [entry.id, {entry, link: links[index]}]));
  const search = document.querySelector("#search");
  const sidebar = document.querySelector(".sidebar");
  const toc = sidebar.querySelector(".toc");
  const menu = document.querySelector(".menu-button");
  const backdrop = document.querySelector(".backdrop");
  const reader = document.querySelector("#reader");
  const mobile = matchMedia("(max-width: 800px)");
  const status = document.querySelector("#copy-status");
  let current;
  let searchable;

  function setMenu(open, restoreFocus = true) {
    const wasOpen = document.body.classList.contains("toc-open");
    open = open && mobile.matches;
    document.body.classList.toggle("toc-open", open);
    backdrop.hidden = !open;
    menu.setAttribute("aria-expanded", String(open));
    menu.setAttribute("aria-label", open ? "关闭目录" : "打开目录");
    sidebar.inert = mobile.matches && !open;
    reader.inert = open;
    if (open) {
      search.focus({preventScroll: true});
      revealCurrent();
    }
    else if (wasOpen && restoreFocus) menu.focus();
  }

  function revealCurrent() {
    if (current && !current.link.hidden) current.link.scrollIntoView({block: "nearest"});
  }

  function filter() {
    const query = search.value.trim().toLowerCase();
    if (query && !searchable) {
      searchable = entries.map(entry => {
        const code = [...entry.querySelectorAll(".chapter-label, .filename, code")].map(node => node.textContent).join(" ");
        return `${entry.dataset.number} ${entry.dataset.title} ${entry.dataset.path} ${code}`.toLowerCase();
      });
    }
    let count = 0;
    links.forEach((link, index) => {
      link.hidden = !!query && !searchable[index].includes(query);
      if (!link.hidden) count++;
    });
    groups.forEach(group => {
      group.hidden = ![...group.querySelectorAll("a")].some(link => !link.hidden);
      if (query) group.open = !group.hidden;
      else group.open = !!current && group.contains(current.link);
    });
    const result = document.querySelector(".search-status");
    result.hidden = !query;
    result.textContent = `找到 ${count} 个条目`;
    document.querySelector(".empty-search").hidden = count !== 0;
    if (query) toc.scrollTop = 0;
    else revealCurrent();
  }

  function highlight(code) {
    const source = code.textContent;
    const fragment = document.createDocumentFragment();
    let offset = 0;
    const {palette, runs} = JSON.parse(code.dataset.runs);
    for (const run of runs) {
      const classes = palette[run % palette.length];
      const size = Math.floor(run / palette.length);
      const text = source.slice(offset, offset + size);
      offset += size;
      if (classes) {
        const span = document.createElement("span");
        span.className = classes;
        span.textContent = text;
        fragment.append(span);
      } else fragment.append(text);
    }
    code.replaceChildren(fragment);
  }

  function route(focus = false) {
    if (location.hash === "#template" || location.hash === "#oeis") {
      location.replace("pdf.html" + location.hash);
      return;
    }
    let id;
    try { id = decodeURIComponent(location.hash.slice(1)); } catch { id = ""; }
    if (id === "support-tools-stress-stress_linux" || id === "support-tools-stress-stress_windows") {
      id = "support-tools-stress-pai";
      history.replaceState(history.state, "", "#" + id);
    }
    const next = byId.get(id) || byId.get(entries[0].id);
    if (current) {
      current.entry.hidden = true;
      for (const code of current.entry.querySelectorAll("code[data-runs]")) {
        code.replaceChildren(code.textContent);
      }
      current.link.removeAttribute("aria-current");
    }
    current = next;
    current.entry.querySelectorAll("code[data-runs]").forEach(highlight);
    current.entry.hidden = false;
    current.link.setAttribute("aria-current", "page");
    current.link.closest("details").open = true;
    if (current.link.hidden) {
      search.value = "";
      filter();
    }
    document.title = byId.has(id) ? `./${current.entry.dataset.number}` : "./xcpc";
    status.textContent = "";
    setMenu(false, false);
    if (!mobile.matches) revealCurrent();
    window.scrollTo(0, 0);
    if (focus) current.entry.querySelector("h1").focus({preventScroll: true});
  }

  function legacyCopy(text) {
    const active = document.activeElement;
    const field = document.createElement("textarea");
    field.value = text;
    field.readOnly = true;
    field.style.cssText = "position:fixed;top:0;left:-9999px;opacity:0";
    document.body.append(field);
    field.select();
    try {
      if (!document.execCommand("copy")) throw new Error("copy failed");
    } finally {
      field.remove();
      active?.focus({preventScroll: true});
    }
  }

  function copyLabel(button, name) {
    button.querySelector(".copy-text").replaceChildren(document.getElementById("label-" + name).content.cloneNode(true));
  }

  document.addEventListener("click", async event => {
    const button = event.target.closest(".copy-button");
    if (!button || button.getAttribute("aria-disabled") === "true") return;
    const entry = button.closest(".entry");
    const code = button.closest(".code-card").querySelector("code");
    // Keep keyboard focus on the button while the copy result is visible.
    button.setAttribute("aria-disabled", "true");
    try {
      try {
        if (!navigator.clipboard?.writeText) throw new Error("clipboard unavailable");
        await navigator.clipboard.writeText(code.textContent);
      } catch {
        legacyCopy(code.textContent);
      }
      button.classList.add("copied");
      copyLabel(button, "copied");
      status.textContent = `已复制：${entry.dataset.title}`;
    } catch {
      const range = document.createRange();
      range.selectNodeContents(code);
      getSelection().removeAllRanges();
      getSelection().addRange(range);
      copyLabel(button, "manual");
      status.textContent = "自动复制失败，代码已选中，请手动复制。";
    } finally {
      setTimeout(() => {
        button.classList.remove("copied");
        copyLabel(button, "copy");
        button.removeAttribute("aria-disabled");
      }, 1800);
    }
  });

  const visibleResult = link => !link.hidden && link.closest("details").open;
  search.addEventListener("input", filter);
  search.addEventListener("keydown", event => {
    if (event.isComposing || !["Enter", "ArrowDown"].includes(event.key)) return;
    const first = links.find(visibleResult);
    if (!first) return;
    event.preventDefault();
    if (event.key === "ArrowDown") first.focus();
    else first.click();
  });
  toc.addEventListener("keydown", event => {
    if (!search.value.trim() || event.isComposing || event.altKey || event.ctrlKey ||
        event.metaKey || event.shiftKey || !["ArrowUp", "ArrowDown"].includes(event.key)) return;
    const results = links.filter(visibleResult);
    const index = results.indexOf(event.target);
    if (index < 0) return;
    event.preventDefault();
    if (index === 0 && event.key === "ArrowUp") search.focus();
    else results[index + (event.key === "ArrowUp" ? -1 : 1)]?.focus();
  });
  links.forEach(link => link.addEventListener("click", () => {
    if (link === current?.link) {
      setMenu(false, false);
      current.entry.querySelector("h1").focus({preventScroll: true});
      window.scrollTo(0, 0);
    }
  }));
  menu.addEventListener("click", () => setMenu(menu.getAttribute("aria-expanded") !== "true"));
  document.querySelector(".skip-link").addEventListener("click", event => {
    event.preventDefault();
    setMenu(false, false);
    reader.focus();
  });
  backdrop.addEventListener("click", () => setMenu(false));
  mobile.addEventListener("change", () => {
    setMenu(false);
    if (!mobile.matches) revealCurrent();
  });
  document.addEventListener("keydown", event => {
    if (event.isComposing) return;
    const editing = event.target.matches("input,textarea,[contenteditable=true]");
    if ((event.key === "/" && !editing && !event.ctrlKey && !event.metaKey && !event.altKey) ||
        (event.key.toLowerCase() === "k" && (event.ctrlKey || event.metaKey))) {
      event.preventDefault();
      if (mobile.matches) setMenu(true);
      search.focus();
      search.select();
    }
    if (event.key === "Escape") {
      if (search.value && document.activeElement === search) {
        search.value = "";
        filter();
      } else setMenu(false);
    }
    if (event.key === "Tab" && document.body.classList.contains("toc-open")) {
      const items = [...sidebar.querySelectorAll("input, summary, a[href]")]
        .filter(item => item.getClientRects().length);
      const first = items[0], last = items.at(-1);
      if (event.shiftKey && document.activeElement === first) {
        event.preventDefault(); last.focus();
      } else if (!event.shiftKey && document.activeElement === last) {
        event.preventDefault(); first.focus();
      }
    }
  });
  addEventListener("hashchange", () => route(true));
  route();
})();
