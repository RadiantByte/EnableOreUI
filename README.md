# EnableOreUI

ARM64 LeviLauncher mod that enables the native `/main-menu` Ore UI route without changing other screens.

## Build

With Android NDK and xmake installed:

```sh
xmake f -p android -a arm64-v8a -m release
xmake
```

Archive the built `libEnableOreUI.so` and `manifest.json` at the ZIP root with extension `.levipack`.