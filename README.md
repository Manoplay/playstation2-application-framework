# PlayStation 2 Application Framework

     *******      **     ********
    /**////**    ****   /**///// 
    /**   /**   **//**  /**      
    /*******   **  //** /******* 
    /**////   **********/**////  
    /**      /**//////**/**      
    /**      /**     /**/**      
    //       //      // //    

## Introduction
The PAF (**PlayStation 2 Application Framework**) is a lightweight C++ framework designed to simplify the development of simple PS2 applications and 2D games. It provides straightforward access to the PlayStation 2's essential rendering and input capabilities, allowing developers to focus on application logic instead of low-level hardware details.

The framework currently includes:
* ScreenManager
* Screen
* Basic renderables
* Pad input
* Timer
* Debug console (work in progress)

## The Screen
Within this framework, you instantiate a `ScreenManager` in your `main()` function, switch to a subclass of the `Screen` class, and then call the manager's `main` method. To create a screen, subclass `Screen` and override its constructor to add your `Renderable` objects.

## The Renderables
A `Renderable` is any object that can be drawn on screen. The `Screen` class itself is a renderable, since it includes an internal `Render()` method that is invoked by the `ScreenManager`. You can create a custom renderable by subclassing `Renderable` and overriding the `Render(GSGLOBAL*)` method. The framework provides several basic renderables:
* Square (a simple colored square)
* FontM (ROM font)
* Texture (any texture)

You can instantiate `FontM` and `Texture` through the `ScreenManager`, while `Square` can be created directly.

## Installation
PAF uses CMake with the PS2DEV toolchain (`$PS2SDK/ps2dev.cmake`) and requires `PS2DEV`, `PS2SDK`, and `GSKIT` to be set in your environment.

To configure, build, and install into `$PS2SDK/paf`:

```sh
cmake --preset ps2-release
cmake --build --preset ps2-release
cmake --install build/ps2-release
```

A `ps2-debug` preset is also available. To build without samples, pass `-DPAF_BUILD_SAMPLES=OFF`. To install to a custom directory, pass `--prefix <path>` to `cmake --install`.

### Using PAF in a CMake project
```cmake
find_package(paf REQUIRED)
target_link_libraries(my_app PRIVATE paf::paf)
```
Make sure `CMAKE_PREFIX_PATH` includes `$PS2SDK/paf` (or your custom install prefix).

### Running and debugging with PCSX2
When PCSX2 is installed (for example `/Applications/PCSX2.app` on macOS, or in `PATH`), CMake automatically sets `CMAKE_CROSSCOMPILING_EMULATOR` and generates `run_<sample>` and `debug_<sample>` targets for each sample:

```sh
cmake --build --preset ps2-debug --target debug_dvdscreensaver
cmake --build --preset ps2-release --target run_dvdscreensaver
```

The `debug_*` targets pass `-debugger` to PCSX2 so its built-in debugger opens and breaks at the ELF entry point (enable **Host Filesystem** / `HostFs = true` in PCSX2 settings for samples that load `host:res/...` assets).

> **Note on CLion's Debug button:** official PCSX2 releases do not expose a GDB server/stub, so `mips64r5900el-ps2-elf-gdb` (and CLion's native debugger UI) cannot attach directly to PCSX2. Use the `debug_*` targets (or PCSX2's built-in Qt debugger) instead.

## Samples

### DVD Screensaver
This sample displays a bouncing PAF logo that moves across the screen and changes direction whenever it hits an edge.

![DVD Screensaver](img/dvd.gif)

Located at `src/samples/dvdscreensaver`. 