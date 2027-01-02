# Desktop app, version 1

A window for tidyup, for personal use on one Windows PC. Pinned to Blood 0.0.26. Terms are in
[GLOSSARY.md](../GLOSSARY.md).

## Window

- One window: folder at the top, plan grouped by destination, Apply and Undo at the bottom.
- Opens on Downloads. Browse picks another folder.
- Every move has a tick box, ticked at first.
- A separate screen edits the rules.
- Follows the Windows light or dark setting, or uses dark if that can't be read.

## Moving

- Files move only on Apply, with no extra confirmation.
- Apply moves only ticked files that were in the plan and still exist. It never overwrites.
- Files that can't move are listed with the reason. The rest still move.
- The window then shows a fresh plan.

## Undo and rules

- Undo reverses one run at a time, survives a restart, and shares `.tidyup-log` with the command line.
- Rules live in `.tidyup.conf`. Saving keeps comments and extension rules.
- An error in that file is shown with its line and blocks Apply.

## Not in version 1

Installer, drag and drop, background tidying, and a destination for a single file.

## Build order

1. Done: build a bare window from this repository with one command. Check the folder picker and light/dark setting.
2. Done: share the sorting code between both tools. Add ticked-only moves and failure reasons.
3. Done: main window.
4. Done: rules screen, including saving rules.
5. Done: final checks.

## Finished when

- Preview, untick, apply, undo and rule editing all work from the window.
- Automated tests cover moving, undo and rules.
- A full run and undo on a throwaway folder restores every file exactly.
- It stays responsive with 1,000 files.
- One command builds it, and a desktop shortcut opens it.
