> ## Local fork — Redmi G 2021 / Ryzen 7 5800H (BIOS 909) adaptation
>
> This fork is a personal build for an OpenCore hackintosh (Ryzen 7 5800H + RTX 3060, BIOS 909).
> It is **not** affiliated with upstream trulyspinach and is not intended for general use.
>
> **Changes vs upstream**
>
> `SMCAMDProcessor.kext`
> - Register `PCPR`/`PSTR` **before** `TC0*` keys. VirtualSMC looks up plugin keys with a binary search that requires ascending ASCII order; upstream appended the power keys last, so reads returned `0x84` (NotFound) and macOS showed 0 W.
> - Register `FNum`/`F0Ac`/`F1Ac` fan tachometers, sourced from the EC window (offset `0x9B`/`0x9D`, big-endian 16-bit RPM) read via the companion kext.
>
> `AMDRyzenCPUPowerManagement.kext`
> - **Mobile Cezanne mode**: enabled only when `cpuFamily == 0x19` and the CPU name contains `5800H`; other CPUs keep upstream behavior. Allows P2 (~1.2 GHz) via `PSTATE_LIMIT_MOBILE=2`, faster step-down, and a fallback governor driven by retired-instruction rate (only when the kernel idle hook is absent).
> - **Idle-core frequency reporting**: when APERF/MPERF stop advancing in a deep P/C state, report the current software P-state clock instead of the stale boost value.
> - **EC memory window UserClient**: selector 21 reads 256 bytes of `0xFE00D400` (DSDT `ECF2` OperationRegion), selector 22 writes one byte, selector 20 returns governor diagnostics. These back the fan keys, the real 230 W adapter rating, and other EC readings.
> - Class layout kept ABI-compatible with `SMCAMDProcessor` (new members appended after `superIO`).
>
> **Verified on this machine**: both kexts deployed in EFI; built binaries match deployed UUIDs byte-for-byte. An earlier experimental WMI mode-switch (`WMAA`) was **removed** — it caused a kernel panic and must not be reintroduced.
>
> **Build**: Xcode, Release, x86_64, `ENABLE_USER_SCRIPT_SANDBOXING=NO`. Requires `MacKernelSDK`, Lilu headers and VirtualSMC 1.3.8 SDK headers present locally.
>
> ---
>
SMCAMDProcessor
========
[![Github release](https://img.shields.io/github/downloads/trulyspinach/SMCAMDProcessor/total.svg?color=pink)](https://github.com/trulyspinach/SMCAMDProcessor/releases)
![Github release](https://img.shields.io/github/repo-size/trulyspinach/SMCAMDProcessor.svg?color=blue)
[![Continuous Delivery](https://github.com/trulyspinach/SMCAMDProcessor/actions/workflows/main.yml/badge.svg)](https://github.com/trulyspinach/SMCAMDProcessor/actions/workflows/main.yml)

XNU kernel extension for power management and monitoring of AMD processors.
Also comes with a plugin for [VirtualSMC](https://github.com/acidanthera/VirtualSMC) to export readings to other applications.

~~Please note that this release is at very initial stage of development, make sure you have a proper backup of your EFI folder and never run on any system that matters.~~
This notice has been here since the very beginning of this repository. Although I still wouldn't consider it completely finished, many users, including me, have been running these kexts daily without any major issues. If it's your first time adding these kexts to your system, please ensure you have a backup of your EFI.

Now you can also access the latest(and probably unstable) builds from [Github Action](https://github.com/trulyspinach/SMCAMDProcessor/actions).

## Installation

SMCAMDProcessor now comes in two separate binaries(kernel extensions):
* `AMDRyzenCPUPowerManagement.kext` for all power management features. This kext is also required if you would like to use **AMD Power Gadget**.
* `SMCAMDProcessor.kext` to publish readings to [VirtualSMC](https://github.com/acidanthera/VirtualSMC), which enables macOS applications like iStat to display sensor data. This kext depends on `AMDRyzenCPUPowerManagement.kext` to collect sensor data, thus must be loaded after.

1. Download the kext(s) and application from [Release](https://github.com/trulyspinach/SMCAMDProcessor/releases) page.
   * Optionally, you can instead download the latest(probably unstable) build from [Github Action](https://github.com/trulyspinach/SMCAMDProcessor/actions).
3. Add `AMDRyzenCPUPowerManagement.kext` to kext folder of your bootloader.
4. Edit your bootloader's config file to make sure the kext is enabled.
5. If you're using [VirtualSMC](https://github.com/acidanthera/VirtualSMC) you can also load `SMCAMDProcessor.kext` to publish sensor data.
6. Bootloaders like `OpenCore` will link each kext in the order they present in config file, so make sure `AMDRyzenCPUPowerManagement.kext` comes before `SMCAMDProcessor.kext` as it serves as a dependency.

## Features
* CPU power management for AMD Zen processors. 
* Supports for reading of temperature, energy and frequency data on AMD Zen Processors.
* Manual switching of processor speed.
* PState editing.

<img src="imgs/ani.gif" width="100%">

## AMD Power Gadget
<img src="imgs/all.png" width="80%">

## Editing PState

Since the release 0.3.1, you can now edit your CPU PState using AMD Power Tool.
<img src="imgs/pe.png" width="60%">

To access PState editor:
1. Open AMD Power Tool
2. Go to 'Speed' tab
3. Click 'Advanced Options'

## Fan Control

Due to the amount of request an experimental feature for reading and overriding fan speed is out!
<img src="imgs/fans.png" width="60%">

You can access this menu from menu bar "Open -> SMC Fans" or the button in Power Tool.
Currently only a limited amount of SMC controllers are supported.


#### Safety Notes
* Incorrect PState setting can potentially cause permanent damage to your computer hardware.
* For safety concern, this function was limited to root user only. You can either launch AMD Power Gadget with root user or use `-amdpnopchk` to disable this check.


<img src="imgs/iStats.png" width="40%">


## Contribution
#### If you like this project, please consider supporting it via:

* Give it a star!
* [Buy](https://ko-fi.com/trulyspinach) me a coffee.

* Open an issue(English only) if you encountered any problem or have suggestions.
* or if you're a coding person, feel free to submit a pull request. DM me on Discord if you have any code related questions.

## Credits
* [aluveitie](https://github.com/aluveitie) for various enhancements and fixes.
* [mauricelos](https://github.com/mauricelos) for IT86XXE SMC chip driver.
* [necross2](https://github.com/necross2) for adding support to temperature sensor offset.
* [Shaneee](https://github.com/Shaneee) for the beautiful icon.
* [mbarbierato](https://github.com/mbarbierato), [Lorys89](https://github.com/Lorys89) for NCT6799D SMC chip driver.
* All contributors for various fixes and improvements.


## Notes
* I am still fairly new to macOS kernel development, this software project was initally a hobby project, **and it still is**, to get some reading on my newly built AMD hackintosh computer.

* With that being said, please bear with some of the spaghetti and not-idiomatic codes. Any criticism is much welcomed :)

[![stats](https://github-readme-stats.vercel.app/api?username=trulyspinach&theme=radical)](https://github.com/anuraghazra/github-readme-stats)
