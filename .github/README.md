# ![logo](https://raw.githubusercontent.com/azerothcore/azerothcore.github.io/master/images/logo-github.png) AzerothCore

## mod-npc-services

### This is a module for [AzerothCore](http://www.azerothcore.org)

- Latest build status with azerothcore:

[![Build Status](https://github.com/azerothcore/mod-npc-services/workflows/core-build/badge.svg)](https://github.com/azerothcore/mod-npc-services)

![WoWScrnShot_032824_001811](https://github.com/azerothcore/mod-npc-services/assets/2810187/dd8a91e2-872d-4eef-8281-15a1bde0f2e3)

#### Features:

- Character services:

1. Restore Health & Mana
2. Reset Instances (the group leader can also reset them for the whole group)
3. Reset Cooldowns
4. Leave Combat
5. Remove Sickness
6. Repair Items
7. Reset Talents
8. Open Bank
9. Open Mailbox
10. Learn Dual Talent Specialization

### How to install

1. Simply place the module under the `modules` folder of your AzerothCore source folder.
2. Re-run cmake and launch a clean build of AzerothCore.
3. Done.

### Usage

- Add the npc to the world: `.npc add 55002` or `.npc add temp 55002`.
- Enable this module and talk with the Services NPC.

## Credits

* [Poszer](https://github.com/Poszer): (author of the module)
* [Masterking32](https://github.com/masterking32): (Thanks for the help with the module creation & General support)
* AzerothCore: [repository](https://github.com/azerothcore) - [website](http://azerothcore.org/) - [discord chat community](https://discord.gg/PaqQRkd)
