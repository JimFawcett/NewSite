# Cpp_TextFinder — Project Structure

The Cpp_TextFinder project comprises three libraries and one binary. The binary imports all three. The libraries themselves form a chain: `Cpp_TextFinder_Dirnav` imports `Cpp_TextFinder_Cmdline` for the program-command struct, and `Cpp_TextFinder_Output` imports `Cpp_TextFinder_Dirnav` for the `Output` base class. Nothing imports `Cpp_TextFinder_Output` but the binary.

## Libraries

- **Cpp_TextFinder_Cmdline** — parses the command line into a `struct` of program commands that control the behavior of `Cpp_TextFinder_Dirnav`. Specified in [Spec_Cpp_TextFinder_Cmdline.md](Cpp_Spec_driven_Cmdline/Spec_Cpp_TextFinder_Cmdline.md).
- **Cpp_TextFinder_Dirnav** — directory navigation. Reads file contents, runs regex matching, and formats matches into a string with fields joined by ` - ` (space-hyphen-space, per Spec_TextFinder.md §3.4) before emitting them. Creates the regex state machine once per run, not once per file. Defines the abstract base class:
  ```cpp
  class Output {
  public:
      virtual ~Output() = default;
      virtual void output(const std::string& text) = 0;
  };
  ```
  `Cpp_TextFinder_Dirnav` binds to a concrete `Output` via a template parameter. Specified in [Spec_Cpp_TextFinder_Dirnav.md](Cpp_Spec_driven_Dirnav/Spec_Cpp_TextFinder_Dirnav.md).
- **Cpp_TextFinder_Output** — implements `Output::output(...)` according to its specification, [Spec_Cpp_TextFinder_Output.md](Cpp_Spec_driven_Output/Spec_Cpp_TextFinder_Output.md). Handles output errors internally.

Each library's CMake target name matches its component name above.

## Binary

- **Cpp_TextFinder_Entry** — binary project name; produces the executable `Cpp_TextFinder`. Imports the three libraries above. Specified in [Spec_Cpp_TextFinder_Entry.md](Cpp_Spec_driven_TextFinder_Entry/Spec_Cpp_TextFinder_Entry.md).
- Owns the skip list and passes it to `Cpp_TextFinder_Dirnav` for use during traversal.
- On execution, the binary command line is parsed into a program-command struct using `Cpp_TextFinder_Cmdline`.
- An instance of `Cpp_TextFinder_Output` is created and bound to a `Cpp_TextFinder_Dirnav` instance via a template parameter.
- The `Cpp_TextFinder_Dirnav` instance is started at each of the specified (possibly default) root paths in turn and performs a DFS for regex matches on files in each directory tree.

## Build

- Language: C++23. Build system: CMake. These apply to every target below, and each component's `Spec_*.md` names only its own target.
- C++ Modules used for `Cpp_TextFinder_Cmdline`, `Cpp_TextFinder_Dirnav`, and `Cpp_TextFinder_Output`, and for the standard library (`import std;`). `Cpp_TextFinder_Entry` remains a conventional translation unit.
- Toolchain minimums for C++ Modules with `import std;`: GCC 14+, Clang 17+, or MSVC 19.36+ (Visual Studio 2022 17.6+). CMake 3.28+ recommended for module support.
- The integration suite drives the shared [Fixture/](../Fixture/) that Spec_TextFinder.md §6.2 requires, by the rules [Fixture/Fixture.md](../Fixture/Fixture.md) fixes: it reads `cases.txt`, runs each case with `Fixture/` as the working directory, checks the exit code, and compares stdout as bytes, in order or as byte-sorted LF lines per the case's mode, with the run summary (`accessed `) required as the last line emitted in the unordered mode. Before comparing, it replaces `<executable>` in the expected bytes with `Cpp_TextFinder`, per Fixture.md, and it rejects any CR on stdout outright. CMake hands the driver the folder's absolute path as `TEXTFINDER_FIXTURE`, beside `TEXTFINDER_EXE`. The executable runs through `std::system` with each argument double-quoted, so `cmd.exe` passes a `^` or `(` through literally, and with stdout redirected to a capture file in the temporary directory, read back with `std::ios::binary` so no byte is translated and nothing is written into `Fixture/`. The fixture runs beside the suite's own cases rather than in place of them, and reports each failing case by name.

## Notes

- This forms a data pipeline architecture that emits an output immediately following evaluation of a regex match.
- The abstract base class `Output` is the current design choice. A type-erased wrapper (a value-type holding a small polymorphic model) is a viable alternative that decouples callers from inheritance; it is not adopted here.
