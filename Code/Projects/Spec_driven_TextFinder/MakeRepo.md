# MakeRepo - Build and Refresh a Local Spec_driven_TextFinder Repository

This file directs Claude through building a standalone local git repository, `c:\github\JimFawcett\Spec_driven_TextFinder`, from the project directory of the same name inside NewSite, and through refreshing it later with whatever has changed in the project since.

The repository is self-contained. It holds the project's files, plus copies of the web pages that document the project and everything those pages load. A developer serves it with Python and steps through the same page threads NewSite shows. Nothing in it links, loads, or redirects to NewSite.

**Nothing goes to GitHub.** The procedure creates no remote repository, adds no remote, and never pushes. Publishing is a separate decision for the user to make later.

**Start a new conversation before running this.** The procedure reads many files and runs many commands, and a fresh context keeps an earlier session's decisions out of it. Invoke it with a prompt such as "read Code/Projects/Spec_driven_TextFinder/MakeRepo.md and carry it out".

## 1. Parameters

| Name | Value |
|------|-------|
| Project name | `Spec_driven_TextFinder` |
| Source directory | `c:\github\JimFawcett\NewSite\Code\Projects\Spec_driven_TextFinder` |
| Source repository root | `c:\github\JimFawcett\NewSite` |
| Target repository | `c:\github\JimFawcett\Spec_driven_TextFinder` |
| Branch | `main` |

## 2. The Repository Layout

```
Spec_driven_TextFinder/
├── <the project's files and directories, as in NewSite>
├── Pages/        the documentation pages, PageExample.html, and ExploreCode.html
├── css/          the stylesheets the pages load
├── js/           the scripts the pages load
├── images/       the images the pages show
└── Resources/    any other file outside the project that a project file links to
```

`Pages/` sits one level below the root, as NewSite's `Code/` does, so the pages' `../css/`, `../js/`, and `../images/` references resolve without a rewrite.

A developer runs it from the repository root:

```
python -m http.server
```

and opens `http://localhost:8000/Pages/ExploreCode.html`. The pages keep their menu state in cookies, and a browser keeps cookies for `localhost` where it may not for a file opened from disk.

## 3. Ground Rules

- **The source is read-only.** Nothing in NewSite changes. Every edit happens in the target repository.
- **Constitution rule 2 applies.** Invoking this file is the explicit request to read the NewSite files Sections 5 and 6 name and to write the target repository. It authorizes nothing else outside the project.
- **The `archive` directory stays out.** The constitution forbids reading it without a request naming it.
- **This file stays out.** `MakeRepo.md` is not project content.
- **NewSite is the source of truth.** The target repository is rebuilt from NewSite on every run. A change made directly in the target is overwritten, which is why Section 4 refuses to run over uncommitted work there.
- **Local only.** No `gh` command, no remote, no push.
- **Ask before committing.** Show what changed and wait for a go-ahead.
- **Stop on surprise.** If a check fails or a scan finds something this file does not describe, stop and ask.

## 4. Mode and Preflight

The state of the target directory picks the mode:

| Target directory | Mode |
|------------------|------|
| does not exist, or exists and is empty | **Create** - build the repository from nothing |
| a git repository holding `Pages/ExploreCode.html` | **Refresh** - bring it up to date with NewSite |
| anything else | stop and ask |

Run every check for the mode and report the results together before writing anything.

**Both modes:**

1. Report whether NewSite has uncommitted changes under the source paths:
   ```
   git -C c:\github\JimFawcett\NewSite status --porcelain -- Code/Projects/Spec_driven_TextFinder Code/Spec_Driven_Design_*.html Code/LLM_*.html Code/js css js
   ```
   This is information, not a stop. The procedure copies NewSite's working tree as it stands, so uncommitted changes there are exactly the "new changes" a refresh exists to carry across.

**Create:**

2. Confirm the target path with the user before creating the directory.

**Refresh:**

2. `git -C c:\github\JimFawcett\Spec_driven_TextFinder status --porcelain` is empty. If it is not, someone changed the target directly, and the refresh would overwrite that work; stop and show the user what is uncommitted.
3. `git -C c:\github\JimFawcett\Spec_driven_TextFinder remote` prints nothing. If a remote exists, say so; the refresh still never pushes.

## 5. The Project Files

The file set is the project's files that git tracks or would track - committed, staged, or new but not ignored - so build output stays behind and a file the user has just created comes along:

```
git -C c:\github\JimFawcett\NewSite ls-files --cached --others --exclude-standard -- Code/Projects/Spec_driven_TextFinder
```

Drop from that list every path under `archive/`, `MakeRepo.md`, and any listed path that no longer exists on disk (a file deleted but not yet committed). Copy each remaining file byte for byte to the same path relative to the repository root, without normalizing line endings.

Write the repository's `.gitignore` from the lines of NewSite's root `.gitignore` that begin with `Code/Projects/Spec_driven_TextFinder/`, with that prefix stripped.

## 6. The Pages and What They Load

### 6.1 Pages

The documentation forms seven threads, and each thread's page list is a script in NewSite's `Code/js/`: `SpecDrivenProcessPages.js`, `SpecDrivenBehaviorPages.js`, `SpecDrivenCppPages.js`, `SpecDrivenRustPages.js`, `SpecDrivenCSharpPages.js`, `SpecDrivenPythonPages.js`, and `SpecDrivenContextPages.js`. Copy every page those scripts list from NewSite's `Code/` into `Pages/` - 47 pages on 2026-11-29. Also copy `Code/PageExample.html`, which two project documents cite.

Copy `Code/js/SpecDrivenDesignPages.js` nowhere; it is an older list no page loads.

### 6.2 Assets

Collect every local `href` and `src` the copied pages use, other than links to other pages, and copy each target once:

| Reference in a page | Copy from NewSite | Copy to |
|---------------------|-------------------|---------|
| `../css/<name>.css` | `css/<name>.css` | `css/` |
| `../js/<name>.js` | `js/<name>.js` | `js/` |
| `js/<name>.js` (a page-list script) | `Code/js/<name>.js` | `js/` |
| `../images/<name>` | `images/<name>` | `images/` |
| `../AI%20Presentation%202026/<name>` | `AI Presentation 2026/<name>` | `images/` |

On 2026-11-29 that came to eleven stylesheets, eight site scripts, the seven page-list scripts plus `ProjectStoryPages.js` for `PageExample.html`, `favicon.ico`, and three images the LLM pages show. Re-derive the set from the pages, decode `%20` to find a file, and stop if two different source files would land on one name.

Scan the copied stylesheets and scripts for local files they load in turn (`@import`, `url(...)`, a created `script` element, a `fetch`). On 2026-11-29 there were none; `Content.css` imports Google Fonts from the web, which stays.

### 6.3 Linked Files Outside the Project

Scan the project's `.md` files for Markdown links that resolve outside the project directory, skipping links inside code blocks, inline code, and captured program output. On 2026-11-29 the scan found three targets:

| Target | Linked from | Goes to |
|--------|-------------|---------|
| `Code/PageExample.html` | `Page_Structure.md`, `Text_Tone.md` | `Pages/` (Section 6.1) |
| `Code/Spec_Driven_Design_Rust_Process.html` | `Rust_Spec_driven_TextFinder/Prompts_maintainability_Rust_TextFinder.md` | `Pages/` (Section 6.1) |
| `.claude/skills/render-md-details/SKILL.md` | `render_markdown_skill.md` | `Resources/SKILL.md` |

A target that is a documentation page is already in `Pages/`. Copy any other target into `Resources/`.

### 6.4 The Host Page

Every page runs an inline `loadInExplorer()` on load. When the page is the top-level window it sends the browser to `ExploreCode.html?src=<the page's URL>`; inside a frame it does nothing. That redirect waits for the load event and did not fire for a page opened from Windows Explorer in Firefox, so Section 7 adds an earlier redirect to the head of each page. Both send a page opened on its own to the same target: create `Pages/ExploreCode.html` holding the requested page in a frame above a fixed bottom row showing the page's file name beside Sections, Pages, Prev, and Next buttons, styled like the bottom menu of NewSite's `Code/ExploreCode.html`. A NewSite button at the left of the row opens the main site, `https://jimfawcett.github.io/NewSite/PageHost.html`. Inside the frame each page builds its own menus, handles its own keys, and steps through its own thread; the buttons post the same `{ key, value }` messages the original explorer posts, so the page handles them as it would there. The host loads `reset.css` and `ThemeCode.css`, which Section 6.2 already copies.

```html
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8" />
  <title>Spec_driven_TextFinder</title>
  <link rel="icon" type="image/x-icon" href="../images/favicon.ico" />
  <link rel="stylesheet" href="../css/reset.css" />
  <link rel="stylesheet" href="../css/ThemeCode.css" />
  <style>
    html, body { height: 100%; overflow: hidden; }
    iframe { display: block; width: 100%; height: calc(100% - var(--bottommenuh)); border: none; }
    #bottomMenu {
      position: fixed; left: 0; bottom: 0;
      width: 100%; height: var(--bottommenuh);
      display: flex; justify-content: flex-end;
      padding: 0 1rem;
      background: #ccc;
      border: 1px solid var(--dark);
    }
    #filename {
      width: max-content;
      align-self: center;
      margin: 0 1rem;
      font-family: Tahoma, Geneva, Verdana, sans-serif;
      font-size: 0.90rem;
      white-space: nowrap;
      min-width: 0; overflow: hidden; text-overflow: ellipsis;
    }
    .bottomMenuButton {
      width: 5em;
      flex-shrink: 0;
      margin: 0 0.05em;
      padding: 0.25em 0.5em;
      font-size: 0.95rem;
      white-space: nowrap;
      cursor: pointer;
    }
    #newSite { margin-right: auto; }
  </style>
</head>
<body>
  <iframe id="page" title="Spec_driven_TextFinder documentation"></iframe>
  <div id="bottomMenu">
    <button class="bottomMenuButton" id="newSite" title="go to the main site, NewSite">NewSite</button>
    <div id="filename"></div>
    <button class="bottomMenuButton" data-key="sections">Sections</button>
    <button class="bottomMenuButton" data-key="pages">Pages</button>
    <button class="bottomMenuButton" data-key="prev">Prev</button>
    <button class="bottomMenuButton" data-key="next">Next</button>
  </div>
  <script>
    /* holds one page above a button row; a page opened on its own redirects here */
    const START = 'Spec_Driven_Design_Introduction.html';
    const PAGE = /^[\w.-]+\.html$/;
    const frame = document.getElementById('page');
    const src = new URLSearchParams(location.search).get('src');
    const name = src ? new URL(src, location.href).pathname.split('/').pop() : START;
    frame.src = PAGE.test(name) && name !== 'ExploreCode.html' ? name : START;
    frame.addEventListener('load', () => frame.focus());
    /* buttons send the same { key, value } messages the original explorer sends; focus returns to the page so its keys keep working */
    document.querySelectorAll('#bottomMenu button[data-key]').forEach(b =>
      b.addEventListener('click', () => {
        frame.contentWindow.postMessage({ key: b.dataset.key, value: null }, '*');
        frame.focus();
      }));
    document.getElementById('newSite').addEventListener('click', () => {
      location.href = 'https://jimfawcett.github.io/NewSite/PageHost.html';
    });
    /* each page posts its file name on load; show it and keep the address on the page shown */
    window.addEventListener('message', e => {
      if (typeof e.data === 'string' && PAGE.test(e.data)) {
        document.title = e.data;
        document.getElementById('filename').textContent = e.data;
        history.replaceState(null, '', '?src=' + e.data);
      }
    });
  </script>
</body>
</html>
```

Opened with no `src`, it shows the Introduction, the first page of the Process thread.

## 7. Rewriting References in the Copies

Change reference targets and nothing else.

**Project files.** Point each link of Section 6.3 at its copy, by relative path from the linking file: `Pages/PageExample.html` from the root documents, `../Pages/Spec_Driven_Design_Rust_Process.html` from the Rust record, `Resources/SKILL.md` from `render_markdown_skill.md`.

**README.md.** Its `## Web Pages` section, the last in the file, describes pages under `NewSite/Code/`. In the copy, replace that section, from its heading to the end of the file, with the text between the markers below. This is the one project file whose content changes beyond a link target.

<!-- begin README section -->

## Web Pages

`Pages/` holds the pages that document this project, built to [Page_Structure.md](Page_Structure.md). They form seven threads, each a sequence of pages read in order: Process, Behavior, one thread for each language - C++, Rust, C#, and Python - and References. Most pages carry the full text of the prompt records behind the documents they discuss, in collapsed blocks at the end.

The pages keep their menu state in cookies, and a browser may keep no cookies for a file opened from disk, so serve the pages rather than opening them directly. From the repository root, with Python 3 installed:

```
python -m http.server
```

Then open <http://localhost:8000/Pages/ExploreCode.html>. It starts at the Introduction, the first page of the Process thread. Stop the server with Ctrl+C.

The header row on every page crosses to another thread. Within a page and a thread, the keyboard does the rest:

| Key | Action |
|-----|--------|
| `N` / `P` | next / previous page in the thread |
| `D` / `U` | next / previous section in the page |
| `Q` | show or hide the thread's page list |
| `S` | show or hide the page's section list |
| `T` / `E` | top / end of the page |
| `H` | back to the Introduction |
| `K` | show or hide the full key list |

<!-- end README section -->

**Pages.**

| Old target | New target |
|------------|------------|
| `js/<name>.js` | `../js/<name>.js` |
| `../AI%20Presentation%202026/<name>` | `../images/<name>` |
| `https://github.com/JimFawcett/NewSite/tree/main/Code/Projects/Spec_driven_TextFinder` | `../README.md` |
| `https://github.com/JimFawcett/NewSite/<blob\|tree>/main/Code/Projects/Spec_driven_TextFinder/<path>` | `../<path>` |
| `https://github.com/JimFawcett/NewSite/<blob\|tree>/main/Code/<page>.html`, for a page in `Pages/` | `<page>.html` |
| a link to a page `Pages/` does not hold | remove the `<a>` and keep its text |

Keep any `#fragment`. On 2026-11-29 the pages held about 380 GitHub links into the project. Three of them name files that do not exist in NewSite either - `CSharp_Spec_driven_TextFinder/Demo_9-16-2026.md`, `Cpp_Spec_driven_TextFinder/Spec_Cpp_Output.md`, and `Prompts_Spec_Textfinder.md` (case differs from `Prompts_Spec_TextFinder.md`). Rewrite them like the rest and list them in the report. `PageExample.html` links to `AIBites_SpecDev.html` and two `ProjectStory_*.html` pages, which lose their links under the last row.

Beyond reference targets, every page in `Pages/` except `ExploreCode.html` gets one added line, directly after its `<meta charset="UTF-8" />`, so a page opened on its own moves into the host before it renders:

```html
  <script>if (window.self === window.top) location.replace('ExploreCode.html?src=' + encodeURIComponent(location.href));</script>
```

`location.replace` keeps the bare page out of the browser history, so Back does not return to it and redirect again. Leave `loadInExplorer()` as it is; inside the host it does nothing.

**Scripts.**

- `js/Content.js`: `goHome()` and the fallback in `getUrl()` name `../Site/Explore.html`; point both at `ExploreCode.html`. `createSiteNavMenu()` lists eight site explorers; replace the list with the one entry `{ label: 'Spec_driven_TextFinder', url: 'ExploreCode.html' }`. Commented-out code is dead and stays as it is.
- `js/ProjectStoryPages.js`: every entry names a page the repository does not hold. Remove the entries and keep `buildPages()`, so `PageExample.html` builds an empty list, which the page hides.
- Any other copied script or stylesheet that names a NewSite path gets the same treatment: point it at a copy, or remove it.

## 8. Applying the Build

Sections 5 through 7 define the full contents the target should hold. Both modes produce exactly that, from NewSite's current state.

**Create.** Make the target directory, write every file, and run `git init -b main` in it.

**Refresh.** Write every file into the existing target, replacing what is there. Files whose content did not change leave git status untouched, so `git status` afterward shows exactly what NewSite changed since the last run.

Then find the files the build no longer produces: every file git tracks in the target, other than `.gitignore`, that Sections 5 through 7 did not write. Each one is a file NewSite has since deleted or renamed, or a page dropped from a thread. List them for the user and delete them only on a go-ahead.

## 9. Verification

Before committing, check and report:

1. Every relative `href` and `src` in `Pages/`, and every link of Section 6.3 in the project files, resolves to a file in the repository. The three missing files of Section 7 are the only exceptions.
2. No live reference to NewSite remains: search the repository for `github.com/JimFawcett/NewSite`, `../Site/`, and `Explore` followed by a track name, outside comments, prose, and captured output.
3. Every copied project file not rewritten in Section 7 is byte-identical to its source.
4. No path under `archive/`, no build output, and no `MakeRepo.md` is present.

On Create, and on a Refresh that changed any page, stylesheet, or script, run `python -m http.server` from the repository root and ask the user to open `http://localhost:8000/Pages/Spec_Driven_Design_Introduction.html` and confirm: it lands in the host, styled; the `#sections` and `#pages` menus open; Next Page reaches the Constitution page; and the header row's Rust entry reaches the Rust Process page. Stop the server afterward.

## 10. Commit

Show the user `git status --short` and `git diff --stat` for the target, and wait for a go-ahead. Then commit with a lowercase message:

- Create: `imported Spec_driven_TextFinder with its documentation pages`
- Refresh: `refreshed from NewSite`, followed by a one-line summary of what changed, such as `refreshed from NewSite - updated Spec_TextFinder.md and three Cpp pages`

If nothing changed, say so and make no commit. Never push.

## 11. Report

Close with one summary: the mode; files added, changed, and deleted per directory; links rewritten by kind with counts; links removed; the missing link targets of Section 7; any surprise the scans found; the result of the browser check, if one ran; and the commit made, if any.
