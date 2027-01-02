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

## Build

Needs Blood 0.0.26. Blood is pre-alpha, so other versions may not work. Tested on Windows 11 only.

```powershell
powershell -ExecutionPolicy Bypass -File build.ps1 -Test    # run every test
powershell -ExecutionPolicy Bypass -File build.ps1          # build both programs
powershell -ExecutionPolicy Bypass -File build.ps1 -Shortcut   # also add a desktop shortcut
```

This builds `tidyup.exe` and `tidyup-desktop.exe`. It needs Clang, the Visual Studio C++ Build Tools and a Windows SDK. The plan for the window is
in [docs/desktop-v1.md](docs/desktop-v1.md).

## License

[MIT](LICENSE)
