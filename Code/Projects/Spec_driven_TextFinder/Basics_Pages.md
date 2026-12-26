read Edit_Pages.md, Constitution.md, Spec_Driven_Design_Behavior_Overview.html, and Spec_Driven_Design_Cpp_Process.html.  Then edit Spec_Driven_Design_[lang]_[part].html, where:
- [lang] is the file-name token `Cpp`, `Rust`, `CSharp`, or `Python`, and [Lang] is its display name C++, Rust, C#, or Python
- [part] is one of Process, Structure, Entry, Cmdline, Dirnav, Output, Testing, Demonstration

The C++ thread is finished and serves as the model: Spec_Driven_Design_Cpp_[part].html shows the result for the same [part].

## All pages

1. Rename the "Page Summary" details block to "[Lang] [part] Basics".
2. Replace its contents with a basic description of the page's subject for a student or developer new to spec_driven_design.  Use Spec_Driven_Design_Cpp_[part].html as the model for length and level:
   - say what the component or activity does, and where it sits in the pipeline Cmdline -> Dirnav -> Output, with Entry wiring them.  Use the component and identifier names the page itself uses.
   - name the specification the page covers and the project specification sections it refines.  Testing and Demonstration have no component specification: cite Spec_TextFinder.md §6 and §6.2 for Testing, and Page_Structure.md §7 and Spec_TextFinder.md §6 for Demonstration.
   - name the main decisions or findings in plain terms, and point to the numbered sections that cover them
   - close by saying what the rest of the page and its prompt records hold.  Where a rendered `Spec_*.md` details block sits directly below the Basics block, say so: "The specification itself sits in the collapsed block below this one."
3. Take every count in the Basics (lines of code or specification, assertions, review items, invocations) from the page's own sections, not from memory or from another language's page.
4. Meld the old Page Summary contents into the numbered sections below the Basics details.  Most of it will already appear there.  Move any fact the sections lack into the section that owns its subject, keep the clearer of two wordings where both say the same thing, and drop nothing.
5. Wrap the Basics contents in a border: put them inside `<div class="detailsBody">` ... `</div>` within the `<details>`, and add `#github .detailsBody { border: 2px solid var(--dark); padding: 0.75rem 1rem; }` to the page's first `<style>` block if it is missing.
6. Leave the Synopsis, the Page_Tree details block, any rendered `Spec_*.md` block, and the prompt records unchanged.

## Page 0 (Process) only

7. Describe the [Lang] process as a whole: what spec-driven design means, the Constitution's two rules, the steps this language's specifications and code went through, what the reviews and the build turned up, and what the prompt records are.  State where [Lang] sits in the order C++, Rust, C#, Python, and if the page says the thread was written with a sibling implementation in view, say so.
8. Add the "Content Structure" sidenote immediately above the `<indent-blocks>` holding the Basics block, worded as on Spec_Driven_Design_Cpp_Process.html with "the C++ implementation" replaced by "the [Lang] implementation".  Add the `.sidenote` and `div.sidenote t-b` rules to the page's second `<style>` block if they are missing.
9. Expect the old Page Summary on this page to hold facts the sections lack, such as a compact list of resolutions or a sentence about what the code was written from.  Move each into the section that owns its subject.

## Pages 1 through 7 only

10. Do not add the "Content Structure" sidenote.  It lives on page 0 only.

Follow Text_Tone.md: active voice, literal verbs, counts as numbers, identifiers in `<code>`, a spaced hyphen instead of an em dash.

I may manually edit pages between conversation turns.  Reread the edited file when needed to avoid overwriting my edits.
