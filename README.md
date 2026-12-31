> **Warning — personal kernel, not a general release.** This repository holds
> fixes and settings made for one specific Oppo A12 and one specific software
> setup (see "Tested device and software" below). It is published so the work
> is not lost, not as a supported product. Flashing it on another device, or
> on this device with different software, can break booting, camera, Wi-Fi or
> root. There is no support and no guarantee. Before flashing anything, back
> up your current `boot` image and the `para` partition (MediaTek's small
> boot-flag partition; see "Rescue" below), and keep a known-good boot image
> you can flash back.

# QQ Kernel — Oppo A12 (`bakasu-tuning` branch)

This is the **experimental branch**: the same performance changes as
`ksu-tuning`, but root comes from **BakaSU** instead of plain KernelSU,
with two extra hiding features (NoMount and SUSFS) built in. It exists to
get a newer root stack — including proper module mounting support
("metamodule" support) — onto this old 4.9 kernel. The current head
corresponds to test build **BakaSU7** (2026-12-31). If you want the proven
daily setup, use [`ksu-tuning`](https://github.com/onlywos/qq-kernel-oppo-a12/tree/ksu-tuning); use this branch only
if you specifically want the BakaSU/NoMount/SUSFS stack and accept rougher
edges.

## Tested device and software

| Item | Tested value |
|---|---|
| Device | Oppo A12, 3 GB RAM / 32 GB storage, MediaTek MT6765 (Helio P35) |
| System | LineageOS 19.1 Generic System Image (GSI — a generic Android system image that runs on top of the phone's vendor software), Android 12L |
| Vendor software | Stock Oppo A71 vendor partition (the closed-source hardware layer: camera, modem, fingerprint and similar drivers) |
| Kernel version | Linux 4.9.117, `arm64` |
| Kernel configuration | `arch/arm64/configs/oppo6765_19451_defconfig` |

Not supported, and not tested:

- Any other phone, including other MT6765 phones. The display, touch,
  camera-sensor and power tables in this tree are for the Oppo A12.
- The stock Oppo system (ColorOS). Every fix here was made and tested
  against the GSI above.
- Older vendor software. The camera fix specifically targets the A71 vendor;
  downgrading the vendor to an older release is a different, untested setup.
- Other GSIs or Android versions. They may work, but nobody has checked.

## The four branches

| Branch | What it adds | Status |
|---|---|---|
| [`full-source`](https://github.com/onlywos/qq-kernel-oppo-a12/tree/full-source) (default) | The camera/video and Wi-Fi-driver fixes only. No root solution, no performance changes. | Reference snapshot of the first fully working build |
| [`ksu`](https://github.com/onlywos/qq-kernel-oppo-a12/tree/ksu) | `full-source` + KernelSU root (v0.9.5) + Wi-Fi auto-start built into the kernel. No performance changes. | Root without performance changes |
| [`ksu-tuning`](https://github.com/onlywos/qq-kernel-oppo-a12/tree/ksu-tuning) | `ksu` + CPU/GPU frequency increases, network, memory and storage settings, and double-tap-to-wake. | **Current stable build** (the build the owner runs day to day) |
| [`bakasu-tuning`](https://github.com/onlywos/qq-kernel-oppo-a12/tree/bakasu-tuning) | The same performance changes as `ksu-tuning`, but root comes from BakaSU (a KernelSU fork for old kernels) plus the NoMount and SUSFS hiding features. | Experimental; newer root stack, less mileage |

Internal build names used in commit messages: **cam56** is the build where
front/rear camera and video first worked; **TUNE15** is the stable build
whose change is "Wi-Fi starts by itself, no add-on module needed";
**BakaSU7** is the seventh test build of the BakaSU root stack. They are
identifiers only — what each build changed is described in plain terms in
each branch's README.

## Why this kernel exists

The Oppo A12 ships with a vendor partition built for its stock system. When
a GSI (Generic System Image) replaces the stock system, three things break
with a kernel built from the publicly available community source
(`KAGA-KOKO/Kernel_CPH2083`, branch `stable`):

1. **Camera and local video.** The vendor camera layer expects a MediaTek
   display/media driver called MDP (MediaTek Display Processor) with a
   specific command interface. The community source does not contain a
   working version of it for the A71 vendor, so the camera preview stayed
   black, the camera app hung, and local video playback was green or
   rebooted the phone.
2. **Wi-Fi, hotspot and Bluetooth.** The connectivity driver (MediaTek
   "connsys": Wi-Fi/Bluetooth/GPS/FM radio) is missing from the community
   source; the stock kernel loads it from closed vendor modules. Even after
   grafting in a working driver, nothing told the vendor connectivity
   service that the driver was ready, so Wi-Fi never switched on by itself.
3. **Root.** Current KernelSU releases no longer compile on kernel 4.9, and
   the last version that does (v0.9.5) could not start its daemon on this
   GSI without extra fixes (explained on the `ksu` branch).

This repository is the result of fixing those three problems on the owner's
own phone, one change at a time, testing each build on the phone before
keeping it. It also contains later performance work (higher CPU/GPU
frequencies and scheduler, network, memory and storage settings) on the
branches whose names end in `-tuning` — "tuning" here simply means those
performance settings, each listed explicitly in that branch's README.

## What this branch contains

### Camera and video fix (all branches)

- An MDP driver ported from a MediaTek ALPS (Android reference platform)
  source tree, combined with Oppo's official `mdp_ioctl_ex` command
  interface, running on the kernel's existing cmdq v3 command-queue driver.
- A structure-layout bug fixed: the ported header `mdp_def.h` had one extra
  8-byte field (`extension`) in `cmdqSecDataStruct`, which shifted every
  following field and corrupted the commands sent to the hardware.
- `job_mapping_list` given a static `LIST_HEAD` initialiser (it was used
  before being initialised, which panicked the kernel).
- The camera wait command (`ioctl 0x80307815`, async wait) implemented, and
  the MDP memory (ION) client created in a late initcall.
- Register/base-address tables copied from the stock kernel, not guessed.

Result, confirmed on the phone on 2026-12-26 (build name cam56): front and
rear camera preview and capture work, and local video plays normally.

### Wi-Fi/Bluetooth driver graft (all branches)

The connectivity driver under `drivers/misc/mediatek/connectivity/`
(`bt`, `common`, `fmradio`, `gps`, `wlan`) is grafted in-tree from a Realme
MT6765 kernel source, because the base source has no connectivity driver at
all. With the driver present, Wi-Fi/hotspot/Bluetooth work once the vendor
connectivity service is told the driver is ready by setting the Android
property `vendor.connsys.driver.ready` to `yes`. How (or whether) each
branch sets that property is the main Wi-Fi difference between branches,
described per branch below. Note that the stock vendor connectivity modules
(`.ko` files) cannot be loaded into this kernel — their symbol version
checksums (CRC values) do not match — so the built-in graft is the only
route used here.

### Performance changes

Same as `ksu-tuning`: CPU big cluster 2.383 GHz / small cluster 1.901 GHz /
interconnect 1.101 GHz at stock voltages, GPU 730/580/400 MHz, TCP BBR +
fq_codel, KSM page deduplication, BFQ storage scheduler built in, touch
input boost, CIFS/NFS filesystems, and double-tap-to-wake
(`/proc/touchpanel/double_tap_enable`, enabled at boot by the
`modules/qq_dt2w/` module in this branch). Runtime settings still come
from the companion module in
[onlywos/qq-tuning](https://github.com/onlywos/qq-tuning).

### Root: BakaSU instead of KernelSU

BakaSU is a KernelSU fork aimed at old kernels (3.4–6.18). Here it lives in
`drivers/kernelsu/` (the directory name is inherited) and is integrated
with manual hooks, like the KernelSU branches. Differences that matter in
practice:

- **Modules are plain directories.** BakaSU's daemon does not mount the
  `modules.img` image file that KernelSU v0.9.5 uses; modules live as
  folders in `/data/adb/modules`. Migrating from the KernelSU branches
  means extracting your modules out of `modules.img` first, or reinstalling
  them.
- **Manager app:** you need the BakaSU manager (the owner used BakaSU
  v1.0.0); it is not in this repository.
- **Reboot hook care:** the manual reboot hook must only intercept
  KernelSU's special file-descriptor-install magic value (`0xDEADBEEF`).
  Returning the handler's result for a normal reboot rejects it and the
  phone hangs on a black screen. This branch contains the fix; normal
  reboot is phone-confirmed.

### Hiding features: NoMount and SUSFS

- **NoMount v2.4.1** (`fs/nomount/`): lets modules inject files into the
  system without creating visible mounts (mounts are a common root
  detection signal). It needs a separate metamodule ZIP installed through
  the manager. Phone-confirmed: a test file injected into `/system/etc/`
  was readable with no corresponding entry in `/proc/mounts`.
- **SUSFS v1.5.5** (`fs/susfs.c`, kernel-4.9 branch): hides root traces —
  suspicious paths (`sus_path`), file metadata (`sus_kstat`), spoofed
  `uname`/kernel command line, and hiding of KernelSU/SUSFS symbols.
  `sus_mount` and open-redirect are off because NoMount handles mounting
  and redirection. Phone-confirmed so far: symbol hiding works
  (`grep -c susfs /proc/kallsyms` prints `0` while SUSFS is active).
  **Not yet verified on the phone:** that `sus_path` hiding and the
  uname/cmdline spoofing actually take effect — the code is built in, but
  nobody has confirmed those specific behaviours yet, so do not rely on
  them.

### Wi-Fi auto-start on this branch

The BakaSU daemon-start fragment in
`drivers/kernelsu/runtime/ksud_integration.c` does contain the same
`setprop vendor.connsys.driver.ready yes` line as the KernelSU branches.
However, during this branch's phone tests the connsys-ready add-on module
was also installed, so Wi-Fi auto-start from the kernel line alone has not
been isolated and confirmed here. Keeping the
[qq-connsys-ready](https://github.com/onlywos/qq-connsys-ready) module
installed is the tested configuration; removing it is an experiment.

### Configuration warning

The `.config` at the root of this branch is a leftover copy from
`ksu-tuning` and does **not** enable this branch's root features. The
tested build additionally had these options on: `CONFIG_KALLSYMS_ALL=y`,
`CONFIG_KSU_SUSFS=y` (with `SUS_PATH`, `SUS_KSTAT`, `SPOOF_UNAME`,
`SPOOF_CMDLINE_OR_BOOTCONFIG` and `HIDE_KSU_SUSFS_SYMBOLS`; `SUS_MOUNT` and
`OPEN_REDIRECT` off) and `CONFIG_NOMOUNT=y`. Building with the committed
`.config` unchanged will not reproduce the tested build.

## Requirements before flashing

- An Oppo A12 matching "Tested device and software" above, with an unlocked
  bootloader and a custom recovery (the owner's recovery is
  [onlywos/qq-recovery-oppo-a12](https://github.com/onlywos/qq-recovery-oppo-a12)).
- A backup of your current, working `boot` image, stored off the phone.
  This repository contains **source code only — no ready-to-flash boot
  image** — so you must build the kernel and pack it into a boot image
  yourself (see "Building from source").
- A backup of the `para` partition. On this MediaTek phone, a leftover
  "boot into recovery" flag in `para` makes every boot go to recovery,
  which looks exactly like a broken kernel. Clearing it is part of the
  rescue procedure below.
- Fingerprint note: fingerprint unlock on the GSI also needs vendor-side
  fixes that are **not** in this kernel; they live in
  [onlywos/qq-gatekeeper-tee](https://github.com/onlywos/qq-gatekeeper-tee)
  (Gatekeeper/TEE — Trusted Execution Environment — library links).

## Installing (flashing) a build

1. Build `Image.gz-dtb` from the branch (see "Building from source").
2. Pack it into a boot image using your stock A71 `boot.img` as the base,
   keeping its ramdisk and Android Verified Boot (AVB) footer, replacing
   only the kernel. (This is how every build here was produced and tested;
   flashing a bare kernel image without the stock ramdisk/footer was not
   the tested route.)
3. Flash the resulting image to the `boot` partition, either from custom
   recovery or with `fastboot flash boot <image>` from a computer.
   (Fastboot may print a harmless `Failed to fetch first 1048576 bytes of
   super` message on this phone; `Writing ... OKAY` is what matters.)
4. If the phone then boots into recovery every time, clear the `para` flag
   (see "Rescue") before concluding the kernel is broken.
5. First boot can take longer than usual. Verify with the checks below.

## Verifying the install

Basic checks after booting (in a terminal app or `adb shell`):

```sh
uname -r
getprop vendor.connsys.driver.ready
```

Expected: kernel version `4.9.117...`, and the property value described for
this branch below. Then test by hand: front and rear camera preview and
photo, a local video file, Wi-Fi, hotspot, Bluetooth, and fingerprint
unlock.

Expected on this branch: the phone boots to the home screen, Wi-Fi
auto-starts (with the connsys-ready module installed, the tested setup),
the BakaSU manager shows working root, modules in `/data/adb/modules` are
active after reboot, normal reboot from the power menu works, and as root:

```sh
grep -c susfs /proc/kallsyms
getprop vendor.connsys.driver.ready
```

Expected: `0` (SUSFS symbols hidden) and `yes`.

## Rescue / rollback

If the phone does not boot, bootloops, or always lands in recovery:

1. Boot into custom recovery (or fastboot) and flash your backed-up,
   known-good `boot` image back.
2. Clear the MediaTek `para` boot flag from the recovery terminal:

   ```sh
   dd if=/dev/zero of=/dev/block/by-name/para bs=32 count=1
   ```

   This zeroes the first 32 bytes of `para`, removing a leftover
   "boot to recovery" instruction. It does not erase user data.
3. Reboot. If it still fails, the problem is not the `para` flag — restore
   the full backup you made before flashing.

## Building from source

There is **no GitHub Actions workflow and no build script in any branch of
this repository**, and no prebuilt image is published. The builds were made
locally with the following known recipe; treat it as a starting point, not
a one-command guarantee:

- Toolchain: GCC 4.9 Android cross-compiler
  (`aarch64-linux-android-` prefix). A Clang build was tried once and the
  result did not boot, so Clang is not the tested route.
- Environment: `ARCH=arm64`, `TARGET_PRODUCT=full_oppo6765`.
- Configuration: `oppo6765_19451_defconfig`
  (`arch/arm64/configs/`). Branches with root/performance changes also
  carry a full `.config` at the repository root reflecting the built
  configuration (see the branch notes for exceptions).
- The old tree needs small host-side fixes on a modern machine: the
  MediaTek DrvGen tool converted from Python 2 to Python 3, `python=python3`
  passed to `make`, `HOSTCFLAGS=-fcommon`, extra `-I` include paths for
  several `drivers/misc/mediatek/...` header directories, and a set of
  `-Wno-error=...` flags so old warnings do not stop the build.
- Target: `make Image.gz-dtb`, then pack into a boot image as described
  under "Installing".

## Known limitations

- Experimental: newer root stack, tested on one phone for a short time
  (head build confirmed 2026-12-31: boots, Wi-Fi auto-starts, modules work,
  normal reboot works). Long-term stability is unknown.
- SUSFS `sus_path` hiding and uname/cmdline spoofing are built in but not
  yet verified on the phone.
- Wi-Fi auto-start without the connsys-ready module is not isolated/tested
  on this branch (see above).
- The committed root `.config` does not reproduce the tested build (see
  "Configuration warning").
- Module storage differs from the KernelSU branches (plain directories,
  not `modules.img`); plan migration before switching.
- Overclocking is at stock voltages and stable on the owner's phone;
  another unit could differ.
- Everything in "Tested device and software" applies.

## Credits and licence

- Base source: `KAGA-KOKO/Kernel_CPH2083` (`stable` branch), itself derived
  from Oppo/MediaTek MT6765 kernel source.
- Connectivity driver graft: Realme MT6765 kernel source (in-tree
  `drivers/misc/mediatek/connectivity/`).
- MDP camera/media driver: ported from a MediaTek ALPS source tree plus
  Oppo's official `mdp_ioctl_ex` interface.
- Root and hiding features, where present, keep their own upstream
  licences and copyrights: KernelSU, BakaSU, SUSFS and NoMount (see each
  branch's notes). `drivers/kernelsu/LICENSE` is the GNU General Public
  License version 2 (GPLv2).
- The kernel itself is GPLv2; see `COPYING` at the repository root. No
  additional licence is claimed for the owner's changes beyond the licences
  already in the tree.

## Related repositories

- [onlywos/qq-recovery-oppo-a12](https://github.com/onlywos/qq-recovery-oppo-a12) — custom recovery for this phone.
- [onlywos/qq-connsys-ready](https://github.com/onlywos/qq-connsys-ready) — add-on module that sets `vendor.connsys.driver.ready=yes` at boot (needed only on branches that do not set it in the kernel).
- [onlywos/qq-gatekeeper-tee](https://github.com/onlywos/qq-gatekeeper-tee) — fingerprint Gatekeeper/TEE vendor fixes for the GSI.
- [onlywos/qq-tuning](https://github.com/onlywos/qq-tuning) — companion module applying runtime performance settings (compressed swap, memory limits, storage scheduler choice, charging current, and similar) on top of the `-tuning` branches.
