# EnableOreUI

A small native mod for Minecraft Bedrock that enables Ore UI for the `/main-menu` route only.

## Windows x64

Build using xmake and the Visual Studio C++ toolchain:

```sh
xmake f -p windows -a x64 -m release
xmake
```

Load `EnableOreUI.dll` using a compatible native mod loader before the main menu initializes.

## Android ARM64

The original Android implementation remains unchanged. Build using xmake and Android NDK:

```sh
xmake f -p android -a arm64-v8a -m release
xmake
```