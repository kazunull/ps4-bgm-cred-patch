# ps4-bgm-cred-patch

A small credential patch that lets an **ordinary PS4 homebrew app play background audio on firmware 14.02** — the music keeps playing in the home menu and when a retail game launches.

Extracted from the [JuiceBox](https://github.com/kazunull/JuiceBox) music player. Confirmed on FW 14.02: audio survived launching GTA 5.

## What it does

PS4's audio server (`SceMusicCoreServer`) only lets a process register as a background music source if that process has system credentials. On a normal homebrew app the companion registration fails with `0x80FD0009`. This patch sets the three Sony credential fields on the app's **own** process so the registration is accepted.

```c
#include "cred_patch.h"

if (patch_creds())          /* returns 1 on success */
    /* now sceCustomMusicCoreGetBgmAuthorityStatus returns authorized */
```

## How it works

- Uses GoldHEN's `kexec` gate (syscall 11) to run a tiny helper in kernel context.
- Reads `td = %gs:0`, `proc = *(td + 8)`, `ucred = *(proc + 0x40)`.
- Writes the three credential fields:
  - `ucred + 0x58 = 0x3801000000000013` (sceProcType)
  - `ucred + 0x60 = 0xffffffffffffffff` (sonyCred)
  - `ucred + 0x68 = 0xffffffffffffffff` (sceProcCap)
- Reads the values back and only reports success if they match.

After this, connecting to `SceMusicCoreServer` succeeds and `sceCustomMusicCoreBgmOutput` can be used to stream PCM that survives an app switch.

## Safety

- **RAM only**, on the app's **own** process. No writes to flash or system files. No system process is modified.
- A reboot reverts everything. No brick risk from the patch itself.
- Standard PS4 homebrew territory — the credential values come from public work (see credits).

## Requirements

- Jailbroken PS4 on **FW 14.02** with **GoldHEN** (provides the `kexec` entry point).
- `log.h` here is a minimal `printf` logger so the file builds on its own; swap in your own logger if you have one.

## Credits

- [jkpatch](https://github.com/jogolden/jkpatch) — documented the `ucred` field offsets.
- [BackSound](https://github.com/Mikadolebg/BackSound) — companion / BGM reference.
- GoldHEN and ps4-hen — the `kexec` gate and FW 14.02 groundwork.

## Author & license

Written by **[KazuNull](https://github.com/kazunull)**. MIT License — you may use, modify and redistribute this, **but you must keep the copyright notice** (see [LICENSE](LICENSE)), so credit stays with the author.
