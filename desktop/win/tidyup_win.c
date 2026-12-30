// The few Windows calls the window needs that Blood's `ui` package does not offer.
// Paths cross this boundary as UTF-8 without a terminating NUL.
#define WIN32_LEAN_AND_MEAN
#define UNICODE
#define _UNICODE
#define COBJMACROS
#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <stdint.h>
#include <stdlib.h>

enum { FAILED_CALL = -1, CANCELLED = 0 };

// Writes `wide` to `out` as UTF-8. Returns its length, or -1 if it does not fit.
static int32_t to_utf8(const wchar_t *wide, uint8_t *out, size_t cap) {
    char *dst = (char *)out;
    int limit = cap > INT32_MAX ? INT32_MAX : (int)cap;
    int n = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide, -1, NULL, 0, NULL, NULL);
    if (n <= 1 || n > limit) return FAILED_CALL;
    if (WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, wide, -1, dst, limit, NULL, NULL) != n) return FAILED_CALL;
    return n - 1;
}

// Returns a NUL-terminated wide copy that the caller frees, or NULL.
static wchar_t *to_wide(const uint8_t *text, size_t len) {
    if (len == 0 || len > 32767) return NULL;
    wchar_t *wide = calloc(len + 1, sizeof *wide);
    if (wide && MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, (const char *)text, (int)len, wide, (int)len) == 0) {
        free(wide);
        return NULL;
    }
    return wide;
}

// 1 if apps should be light, 0 if dark, -1 if Windows does not say.
int32_t tidyup_win_apps_light(void) {
    DWORD value = 0, size = sizeof value;
    LSTATUS rc = RegGetValueW(
        HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, NULL, &value, &size
    );
    return rc == ERROR_SUCCESS ? value != 0 : -1;
}

// Writes the path of the user's Downloads folder. Returns its length, or -1.
int32_t tidyup_win_downloads(uint8_t *out, size_t cap) {
    PWSTR path = NULL;
    int32_t n = FAILED_CALL;
    if (SUCCEEDED(SHGetKnownFolderPath(&FOLDERID_Downloads, 0, NULL, &path))) n = to_utf8(path, out, cap);
    CoTaskMemFree(path);
    return n;
}

// Asks for a folder, starting in `start`. Returns the path's length, 0 if cancelled, or -1.
int32_t tidyup_win_pick_folder(const uint8_t *start, size_t start_len, uint8_t *out, size_t cap) {
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
    if (FAILED(com)) return FAILED_CALL;

    int32_t n = FAILED_CALL;
    IFileOpenDialog *dialog = NULL;
    IShellItem *item = NULL;
    PWSTR path = NULL;
    DWORD options = 0;
    if (FAILED(CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&dialog))) goto done;
    if (FAILED(IFileOpenDialog_GetOptions(dialog, &options))) goto done;
    options |= FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_NOCHANGEDIR | FOS_PATHMUSTEXIST;
    if (FAILED(IFileOpenDialog_SetOptions(dialog, options))) goto done;
    (void)IFileOpenDialog_SetTitle(dialog, L"Choose a folder to tidy");

    wchar_t *from = to_wide(start, start_len);
    if (from) {
        IShellItem *folder = NULL;
        if (SUCCEEDED(SHCreateItemFromParsingName(from, NULL, &IID_IShellItem, (void **)&folder))) {
            (void)IFileOpenDialog_SetFolder(dialog, folder);
            IShellItem_Release(folder);
        }
        free(from);
    }

    HRESULT shown = IFileOpenDialog_Show(dialog, GetActiveWindow());
    if (shown == HRESULT_FROM_WIN32(ERROR_CANCELLED)) { n = CANCELLED; goto done; }
    if (FAILED(shown) || FAILED(IFileOpenDialog_GetResult(dialog, &item))) goto done;
    if (FAILED(IShellItem_GetDisplayName(item, SIGDN_FILESYSPATH, &path))) goto done;
    n = to_utf8(path, out, cap);

done:
    CoTaskMemFree(path);
    if (item) IShellItem_Release(item);
    if (dialog) IFileOpenDialog_Release(dialog);
    CoUninitialize();
    return n;
}
