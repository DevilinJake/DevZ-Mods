# DevZ Full Bag Storage

Put a backpack with things still in it into a car, a tent, a barrel or a crate. In vanilla a
bag has to be emptied before it fits in storage; with this mod it goes in loaded.

- **Players need it too** (it's a normal mod, not a server-only one): the inventory screen on
  the player's side decides what can be dropped where.
- **One level deep.** A loaded bag in a storage, and that's it: no bags in bags in bags.
- **Admins choose the storage.** A whitelist and two blacklists in one settings file on the
  server. No rebuilding: the server sends the lists to players as they join.
- **Works with modded bags and storage.** Any clothing or backpack mod works as it is; storage
  from other mods is one line in the whitelist.

## What it does

| | Vanilla | With this mod |
|---|---|---|
| Empty backpack into a tent, car, barrel | Yes | Yes |
| Backpack **with items** into a tent, car, barrel | No | **Yes** |
| Vest, jacket or trousers with items in the pockets into storage | No | **Yes** |
| Loaded backpack into another backpack | No | No |
| Putting items into a bag while it sits in storage | No | No |

"Bag" here means any clothing with space in it: backpacks, vests, jackets, trousers, pouches.

To use what's in a stored bag, take the bag out (into your hands, onto your back or onto the
ground). While it is stored you see the bag, not its contents, and nothing can be added to it.
That is vanilla's own rule and the mod leaves it alone: it is what keeps storage to one level.

## Where bags can go

Out of the box, the whitelist holds the vanilla storage:

| Whitelist entry | Covers |
|---|---|
| `Transport` | Every car, truck and boat, and modded vehicles built on them |
| `TentBase` | Every tent, the car tent, the party tent and improvised shelters |
| `DeployableContainer_Base` | Barrels, sea chests and wooden crates |

The storage also has to be **placed**: standing in the world, or attached to something that is
(a barrel on a rack). A barrel you are carrying doesn't take loaded bags.

## The one-level rules

1. **Never into clothing or onto another bag.** Only into storage on the whitelist.
2. **A stored bag holds what a bag on your back holds.** A filled protector case, ammo box,
   first aid kit or teddy bear inside the backpack is fine, and so are filled pouches attached to
   a plate carrier: the bag goes in exactly as you were carrying it. Nothing extra is allowed
   either: vanilla never lets a loaded bag sit inside a bag, so it can't be stored that way.
   Admins who want stored bags to hold plain items only can set `AllowFilledContainersInside`
   to `0`.
3. **A storage holding a loaded bag can't go inside another container.** A barrel with a loaded
   backpack in it won't fit in a truck's cargo until the backpack is taken out or emptied. You
   can still pick the barrel up and carry it.

## Settings

`<profiles>\DevZ_FullBagStorage\Config.json` on the server. It is written on the first start;
change it with the server stopped. Players don't need the file.

```json
{
    "ConfigVersion": 1,
    "Enabled": 1,
    "Storage": [
        "Transport",
        "TentBase",
        "DeployableContainer_Base"
    ],
    "StorageBlocked": [],
    "BagsBlocked": [],
    "AllowFilledContainersInside": 1
}
```

| Setting | What it does |
|---|---|
| `Enabled` | `0` switches the mod off (vanilla rules). Bags already stored keep their contents |
| `Storage` | **Whitelist.** Storage that takes loaded bags |
| `StorageBlocked` | **Blacklist.** Storage that never takes them, even if the whitelist covers it |
| `BagsBlocked` | Bags and clothing that can never be stored loaded (they still store empty) |
| `AllowFilledContainersInside` | `1` (default): a stored bag may hold filled cases, as it can on your back. `0`: plain items only, so filled cases have to be emptied or taken out first |

Every entry is a class name, and it also covers everything built on that class. So `Transport`
covers all vehicles, while `OffroadHatchback` covers only the Ada (in every colour). Names are
not case-sensitive. A name the server doesn't know is ignored, so a list can name mods you
don't run.

### Examples

Add storage from other mods (find the class name in the mod's `types.xml` or its page):

```json
"Storage": [
    "Transport",
    "TentBase",
    "DeployableContainer_Base",
    "ExpansionSafeBase",
    "SomeMod_Locker_Base"
],
```

Allow tents but not the car tent, and never let the biggest backpack be stored loaded:

```json
"StorageBlocked": ["CarTent"],
"BagsBlocked": ["AliceBag_ColorBase"],
```

## Changing the lists later

Nothing is ever deleted by a settings change. If a storage comes off the whitelist, or the mod
is switched off, bags already stored in it keep their contents and can be taken out as normal.
Players just can't put more loaded bags in.

Removing the mod completely is different: without it the game goes back to vanilla's rule and
**throws away the contents of bags stored in tents, cars and containers at the next restart**.
Ask players to unpack first, or keep the mod loaded with `Enabled` at `0`.

## Things to know

- **Storage holds far more.** A loaded backpack takes only the bag's own space, so a tent or car
  holds several times what it did. That is the point of the mod, but think about it on raid
  servers: one barrel can be worth a lot more.
- **Server load.** Everything in every stored bag is saved and loaded with the world, the same
  as items stored loose.
- **Other mods that change the same rule** (some storage and backpack mods do): whichever says
  yes wins, so they stack, but this mod's one-level limits only apply to moves it allowed.

## Installing

1. **Build it** from the repo folder:
   ```powershell
   .\build.ps1 FullBagStorage -Key C:\path\to\YourServer.biprivatekey
   ```
2. **Copy `build\@DevZ_FullBagStorage`** into your server folder, add it to `-mod=`, and copy
   its key from `keys\` into your server's `keys\`.
3. Players get the same copy (Workshop or your server pack).

## How it works

DayZ asks two script questions before an item moves into a cargo: "may this item go in there?"
and "does that container take it?". For clothing, the first question says no whenever the
clothing has anything in it and the target isn't a player or a buried stash. The mod adds one
more yes to that question: the target is on the whitelist, is placed in the world, and the bag
passes the one-level checks. The second question is untouched, so every container's own rules
(size, ruined, locked by another mod) still apply.

Vanilla has a matching rule for loading the world after a restart, which empties loaded bags
found anywhere but on a player or in a stash. The mod turns that off for bags inside a storage,
so stored loot survives restarts.

The player's game asks the same questions to decide what the inventory screen offers, so the
server sends its settings to each player when they connect (one small message).

Code: `src\scripts\3_Game\DevZ_FullBagStorage\` (settings and the message to players),
`src\scripts\4_World\DevZ_FullBagStorage\` (the rules) and `src\scripts\5_Mission\` (sending
the settings on connect).
