# STM32F407 Discovery, bare metal (Ubuntu)

## 1. Install
    sudo apt update
    sudo apt install build-essential gcc-arm-none-eabi binutils-arm-none-eabi gdb-multiarch openocd
    code --install-extension ms-vscode.cpptools
    code --install-extension marus25.cortex-debug

## 2. USB permissions
The openocd package ships udev rules. After installing, replug the board (mini-USB, CN1).
If you get LIBUSB_ERROR_ACCESS:

    sudo usermod -aG plugdev $USER   # then log out and in

## 3. Use (open this folder in VS Code)
- Ctrl+Shift+B: build
- Terminal > Run Task > flash
- F5: build, load and debug

You should see the four LEDs light in turn.

## Optional: run without the board
With Renode installed: `renode renode.resc`
