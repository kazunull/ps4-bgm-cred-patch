/*
 * ps4-bgm-cred-patch
 * Background-audio (BGM) credential patch for PS4 homebrew on firmware 14.02.
 *
 * Copyright (c) 2026 KazuNull  <https://github.com/kazunull>
 * Originally written for the JuiceBox project (https://github.com/kazunull/JuiceBox).
 * Released under the MIT License (see LICENSE). If you reuse this code,
 * keep this notice and credit KazuNull.
 */
#pragma once

/* Setzt (wenn aufgerufen) die drei Sony-Credential-Felder des AKTUELLEN Prozesses auf
 * Systemwerte — ueber GoldHENs kexec (syscall 11), nur lesen/schreiben im eigenen ucred.
 * Reboot setzt alles zurueck; kein Flash. Rueckgabe: 1 = Patch erfolgreich (Read-back match),
 * 0 = nicht moeglich (kein Kernel-td, ungueltige Zeiger, oder Read-back mismatch). */
int patch_creds(void);
