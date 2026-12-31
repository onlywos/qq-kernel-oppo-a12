> **Warning — personal kernel, not a general release.** This repository holds
> fixes and settings made for one specific Oppo A12 and one specific software
> setup (see "Tested device and software" below). It is published so the work
> is not lost, not as a supported product. Flashing it on another device, or
> on this device with different software, can break booting, camera, Wi-Fi or
> root. There is no support and no guarantee. Before flashing anything, back
> up your current `boot` image and the `para` partition (MediaTek's small
> boot-flag partition; see "Rescue" below), and keep a known-good boot image
> you can flash back.

# QQ Kernel — Oppo A12 (`ksu-tuning` branch)

This is the **current stable branch**: `full-source` + KernelSU root +
Wi-Fi auto-start + a set of performance changes (higher CPU/GPU clock
frequencies and scheduler, network, memory and storage settings), each
applied and phone-tested one at a time. The stable build from this branch
is called **TUNE15** in commit messages; its defining change over the
previous build is that Wi-Fi starts by itself with no add-on module.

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

### Root and Wi-Fi auto-start

Identical to the [`ksu`](https://github.com/onlywos/qq-kernel-oppo-a12/tree/ksu) branch: KernelSU v0.9.5 (11872) with
manual hooks, the hand-added daemon-start hook, the narrow SELinux
`init`→`su` exception, and the injected init line setting
`vendor.connsys.driver.ready=yes` at boot. Phone-confirmed in the stable
build (2026-12-28): connsys-ready module disabled, property `yes`, Wi-Fi
auto-started across two reboots; camera/video and fingerprint unaffected.
You need the matching KernelSU manager app (v0.9.5 era); it is not in this
repository.

### Performance changes in the kernel

"Tuning" in the branch name means exactly the following, nothing vaguer:

| Area | Change | Why |
|---|---|---|
| CPU frequency (overclock) | Big cluster max 2.301 → **2.383 GHz**, small cluster max 1.800 → **1.901 GHz**, interconnect (CCI) 1.051 → **1.101 GHz**, all at stock voltages | Smoother multitasking/scrolling on a 3 GB phone |
| GPU frequency | Steps 680/500/400 → **730/580/400 MHz** | Same reason, for rendering |
| Network | TCP congestion control **BBR** built in and set as default; **fq_codel** packet scheduler built in | Better throughput/latency behaviour on Wi-Fi/mobile data |
| Memory | **KSM** (Kernel Samepage Merging — deduplicates identical memory pages) enabled | Frees RAM on a 3 GB device |
| Storage I/O | **BFQ** I/O scheduler backported to kernel 4.9 and built in (default scheduler remains CFQ; the companion module selects BFQ at boot) | Fairer storage access under load |
| Touch response | MediaTek touch input boost (`CONFIG_MTK_PERFMGR_TOUCH_BOOST`) enabled | CPU responds faster when the screen is touched |
| Filesystems | **CIFS** (Windows/Samba shares) and **NFS** (Unix network shares) built in | Mounting network shares |
| Double-tap-to-wake (DT2W) | Touch driver sends `KEY_POWER` on double tap (the GSI ignores the stock `KEY_F4` gesture key); switch at `/proc/touchpanel/double_tap_enable` | Wake the phone by double-tapping the screen |

Each change was flashed and checked on the phone individually before being
kept (frequency tables read back from sysfs, scheduler and filesystem lists
checked in `/proc`, temperatures watched; the phone ran around 36 °C in
those checks). Honest note: measured scroll smoothness improved, but
scrolling still does not feel perfectly smooth to the owner — this branch
does not claim to have solved that.

One change was tried and **reverted**: switching off kernel debug options
(build name TUNE7) bootlooped for an unknown reason and is **not** in this
branch.

### Companion modules (runtime settings)

Some settings are applied at boot by small add-on modules rather than the
kernel, so they can be changed without rebuilding:

- **QQ Tuning** — in its own repository,
  [onlywos/qq-tuning](https://github.com/onlywos/qq-tuning): compressed
  swap (zram 1.5 GB, zstd compression), swappiness and low-memory-killer
  limits, CPU frequency floors, selecting the BFQ storage scheduler,
  dirty-writeback ratios, a scheduler boost for the foreground app, the
  charging-current limit, switching KSM on, and making fq_codel the
  default packet scheduler.
- **QQ Double Tap to Wake** (`modules/qq_dt2w/`, v1.0, in this branch):
  writes `1` to `/proc/touchpanel/double_tap_enable` at boot. Without it,
  double-tap-to-wake stays off; there is no Settings toggle for it.

The connsys-ready module is **not** needed on this branch.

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

Expected on this branch: `getprop vendor.connsys.driver.ready` prints
`yes` and Wi-Fi auto-starts with no connsys-ready module; the KernelSU
manager shows working root (11872); and, as root:

```sh
cat /sys/devices/system/cpu/cpu0/cpufreq/scaling_available_frequencies
cat /proc/sys/net/ipv4/tcp_congestion_control
cat /proc/filesystems | grep -E 'cifs|nfs'
cat /proc/touchpanel/double_tap_enable
```

Expected: the big-cluster frequency list tops out at `2383000`, congestion
control reads `bbr`, `cifs`/`nfs`/`nfs4` are listed, and the double-tap
switch reads `1` if the QQ Double Tap to Wake module is enabled.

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

- Overclocking (CPU/GPU frequencies above stock) is at stock voltages and
  was stable on the owner's phone, but silicon varies; another unit could
  be less stable or run warmer. There is no per-device guarantee.
- Scrolling still does not feel perfectly smooth to the owner despite the
  measured improvements.
- KernelSU is pinned to v0.9.5 (newer releases do not compile on 4.9).
- Later local experiments (scheduler utilisation clamping, "uclamp", and
  USB webcam work using UVC, the USB Video Class standard) are **not** in this branch.
- Online (streamed) video could appear shifted on this GSI; local and
  browser video were normal. Not fixed in the kernel.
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
