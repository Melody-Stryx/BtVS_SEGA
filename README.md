# Buffy the Vampire Slayer: Sega Master System

An open-world 8-bit action-adventure set in a persistent, interconnected Sunnydale.

## Development

- IDE: [8bitworkshop](https://8bitworkshop.com/)
- Platform: `sms-sms-libcv`
- Language: C (SDCC + libCV)
- Target: Sega Master System / Mark III

Open [8bitworkshop for Sega Master System](https://8bitworkshop.com/?platform=sms-sms-libcv).

## Core design

Sunnydale is a persistent world, not a collection of episode levels.

- The geography is stable: locations connect and remain part of one world.
- People change location and availability according to schedules and story state.
- Enemies and demons inhabit locations, with individual states and respawn rules.
- Events change persistent world facts and can affect characters, enemies, access and later events.
- Episodes are chains/graphs of events inside the world. They are not separate game modes.
- Optional discoveries and activities can coexist with the canonical episode chronology.

## Engine architecture

- `main.c`: startup, presentation and main loop
- `common.c` / `common.h`: shared LibCV setup and text helpers
- `episode_data.h`: episode metadata
- `world.h` / `world.c`: compact persistent world state, locations, cast, enemy slots and time
- `event_data.h`: event definitions and world-state flags
- `events.h` / `events.c`: event prerequisites and triggering
- `dream_data.h`: timing for the nightmare montage
- `dream_art.h`: six original pixel-art nightmare images encoded for Graphics II

## Current milestone

The game now opens directly on Buffy's nightmare: six full-screen pixel-art flashes separated by brief black frames, with no captions or cutaways to scenes outside her perspective. The montage is automatic and non-interactive. The waking scene and PAUSE-button handling are the next opening tasks. Compilation and emulator output have not yet been verified.

## Next milestones

1. Compile and validate the opening sequence in 8bitworkshop.
2. Replace the remaining prototype text cards with scene artwork.
3. Build the connected Sunnydale map and location transitions.
4. Add player movement and collision.
5. Render people and enemies from world state.
6. Add time progression and character schedules.
7. Connect episode event chains to interactions, discoveries and consequences.
8. Add combat, inventory, dialogue, audio and save data.

## Canon and dialogue

Preserve episode chronology, characters and canonical story outcomes. Use original game dialogue rather than reproducing television scripts verbatim.
