---
layout: guide
title: Small office NAS backup and power protection
permalink: /guides/small-office-nas-backup-setup/
seo_title: Small Office NAS Storage & UPS Backup Setup Guide | Winet
eyebrow: Guide · Storage & backup
heading: A simple NAS backup and power protection setup for small offices
summary: The kit we recommend for keeping an office's files in one safe place, backed up automatically and protected from power cuts. A NAS, the right drives, a UPS and one handy lead.
date: 2026-12-16
kit_heading: The kit, at a glance
kit:
  - product: synology-ds925-plus-4-bay-nas
    role: 1. The NAS
    why: Central storage and automatic backups for the whole office. Four bays, dual 2.5GbE, and room to grow.
  - product: wd-red-plus-6tb-nas-hard-drive
    role: 2. The drives
    why: Reliable 24/7 NAS drives, ideal for the DS925+ on DSM 7.3 or later. Buy at least two matching drives.
  - product: apc-back-ups-950va-bx950mi
    role: 3. The UPS
    why: Keeps the NAS, router and switch running through power cuts, with surge protection and voltage regulation.
  - product: iec-c14-to-4-gang-uk-socket-lead
    role: 4. The lead
    why: Turns one IEC outlet on the UPS into four UK sockets for your router, switch and broadband box.
faq:
  - q: What is NAS storage?
    a: NAS (network-attached storage) is a box of hard drives on your office network. Everyone saves and shares files on it, and it can back up every computer automatically, so files aren't scattered across laptops and USB sticks.
  - q: Do I need a UPS for a NAS?
    a: We strongly recommend one. A sudden power cut can corrupt data or damage drives in a NAS. A UPS keeps it running through short cuts and gives it time to shut down safely.
  - q: Can I use WD Red Plus drives in the Synology DS925+?
    a: Yes, on DSM 7.3 or later. Synology's DSM 7.3 update (October 2025) lets its 2025 Plus models, including the DS925+, use third-party drives such as WD Red Plus. The Amazon listing still says Synology-branded drives only, but that predates the update. Make sure the NAS is on DSM 7.3 or later before you set up the drives.
  - q: How many drives should I buy?
    a: At least two of the same size, so the NAS keeps a mirrored copy and survives a drive failing. With four drives you get more space and can still survive one failure.
  - q: Is a NAS enough on its own?
    a: Follow the 3-2-1 rule; three copies of your data, on two types of storage, with one off-site or in the cloud. Most NAS units can send their own backup to the cloud automatically.
---

## Why a NAS?

Most small offices start with files scattered across laptops, an old shared PC and a couple of USB drives. It works until a laptop is lost, a drive fails or ransomware strikes. A NAS gives everyone one safe, shared place for files and backs up every computer automatically.

## Why the drives matter

A NAS runs all day, every day, so it needs drives built for that. WD Red Plus drives are designed for exactly this, and since Synology's DSM 7.3 update the DS925+ accepts them, so you don't need pricier Synology-branded drives. (The Amazon listing still says "Synology drives only", but that predates DSM 7.3.) Buy at least two matching drives so the NAS can keep your data safe if one fails.

## Don't skip the UPS

A power cut at the wrong moment can corrupt a NAS. A UPS such as the APC Back-UPS 950VA keeps the NAS, router and switch running through short cuts and gives the NAS time to shut down cleanly in a long one. It also smooths out surges and brownouts.

## The lead that ties it together

Office UPS units have IEC sockets, not UK sockets. Plug the NAS straight into one IEC outlet, then use an IEC C14 to 4-gang UK lead in another for the router, switch and broadband box. Keep the total within the lead's 10A rating and the UPS's 520W rating.

## How we'd set it up

1. Put the NAS, router and network switch near each other, ideally in a cool, ventilated spot.
2. Make sure the NAS is running DSM 7.3 or later before creating the storage pool on the WD Red Plus drives.
3. Plug the NAS into the UPS, and the router and switch into the 4-gang lead on the UPS.
4. Connect the UPS's USB cable to the NAS if supported, so it shuts down safely during a long power cut.
5. Set up a shared folder for each team and automatic backups for every computer.
6. Add an off-site or cloud copy of the NAS, so a fire, flood or theft can't take everything.
