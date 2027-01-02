# tidyup

Sorts the files in a messy folder into subfolders by type: Images, Videos, Audio, Documents,
Spreadsheets, Archives, Installers, Code and Other. Written in [Blood](https://github.com/anomalyco/blood).

```sh
tidyup Downloads            # show what would move; changes nothing
tidyup --apply Downloads    # move the files
tidyup --undo Downloads     # put back the files from the last run
```

- It never overwrites: a clashing name becomes `photo (1).jpg`.
- It only looks at files directly inside the folder. Subfolders are left alone.
- It skips hidden files, shortcuts and unfinished downloads.
- `--undo` works one run at a time, using a `.tidyup-log` file kept in the folder. It leaves empty subfolders behind.

Don't let other programs write to the folder while it runs: the check for an existing name and the
move are two separate steps.

## Window

`tidyup-desktop.exe` opens on Downloads, or on the folder you name. It lists each file under the
folder it would go to. Untick anything that should stay, then press Move. Undo puts the last run
back, and works across the window and the command line. Rules edits the settings below, keeping any
comments you wrote in the file.

## Settings

To use your own folders, put a file called `.tidyup.conf` in the folder you tidy:

```text
# type or extension = folder
Images = Photos & Videos
Videos = Photos & Videos
.epub = Books
Other = -
```

The types are Images, Videos, Audio, Documents, Spreadsheets, Archives, Installers, Code and Other.
An extension's rule beats its type's rule, and `-` leaves those files where they are. Anything you
don't mention uses the usual folder. A mistake in the file stops the run before anything moves.

## Why Blood

What the language gives this project:

- **File access is visible in the code.** A function that touches files must say
  `needs { std.sys.Fs }`. The code that picks a file's folder doesn't, so the compiler refuses to
  build it if it tries to read or move anything.
- **Failures can't be forgotten.** Functions list how they can fail, and callers must handle each
  failure or pass it on. That is how a locked or missing file becomes a reason on screen.
- **Tests never touch real files.** They swap the disk for one in memory, so moving, undoing and
  saving rules are tested without risk. The window's layout and buttons are tested without opening it.
- **One language for both programs.** The command line and the window share the same sorting and undo
  code. Only 93 lines of C are needed, for the folder picker, Downloads and light or dark mode.
- **Small programs.** There is no browser engine or Blood runtime to install.

Measured on one Windows 11 PC with Blood 0.0.26:

| | Command line | Window |
|---|---|---|
| Program size | 0.8 MB | 1.8 MB |
| Time to start | about 10 ms | about 0.6 s |
| Preview of 1,000 files | about 0.17 s | |
| Memory in use | | about 125 MB |

These aren't comparisons: the same tool hasn't been written in another language.

The costs: Blood is pre-alpha and experimental on Windows, so updates may break the build. The mouse
wheel scrolls slowly, and some accessibility tools can't fill in the text boxes on the Rules screen.

## Build

Needs Blood 0.0.26. Blood is pre-alpha, so other versions may not work. Tested on Windows 11 only.

```powershell
powershell -ExecutionPolicy Bypass -File build.ps1 -Test    # run every test
powershell -ExecutionPolicy Bypass -File build.ps1          # build both programs
powershell -ExecutionPolicy Bypass -File build.ps1 -Shortcut   # also add a desktop shortcut
```

This builds `tidyup.exe` and `tidyup-desktop.exe`. Building needs Clang, the
Visual Studio C++ Build Tools and a Windows SDK. Running them on another PC needs the Microsoft Visual
C++ runtime, which many PCs already have. The plan for the window is in
[docs/desktop-v1.md](docs/desktop-v1.md).

## License

[MIT](LICENSE)
