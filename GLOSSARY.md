# tidyup

Sorts the loose files in one folder into subfolders, with a preview and a way back.

## Language

**Folder**:
The one directory being tidied. Only files directly inside it are considered.
_Avoid_: Target, root, source

**Type**:
A built-in group of file extensions, such as Images or Documents.
_Avoid_: Category, kind

**Rule**:
A choice of **Destination** for one **Type** or one extension. An extension's rule beats its type's rule.
_Avoid_: Setting, mapping

**Destination**:
The subfolder of the **Folder** that a file goes to.
_Avoid_: Target, output

**Move**:
One file and the **Destination** and name it would get.
_Avoid_: Action, operation

**Plan**:
The list of **Moves** shown before anything changes.
_Avoid_: Preview, queue

**Run**:
One applied **Plan**, or the ticked part of it. **Undo** reverses the most recent run.
_Avoid_: Batch, session

**Undo**:
Putting the files of the most recent **Run** back where they were.
_Avoid_: Revert, rollback
