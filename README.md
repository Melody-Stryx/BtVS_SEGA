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
- `episode_data.h`: episode metadata
- `world.h` / `world.c`: compact persistent world state, locations, cast, enemy slots and time
- `event_data.h`: event definitions and world-state flags
- `events.h` / `events.c`: event prerequisites and triggering

The engine uses fixed-size arrays and compact integer IDs rather than dynamic allocation, keeping memory use predictable on the Master System.

## Current milestone

Establish the world-state and event foundations before building the map renderer and player movement. The opening prototype now follows the pilot's order: the Sunnydale High teaser, title card, Buffy's nightmare montage, then morning. The nightmare beats are stored separately in `dream_data.h`. The event definitions remain scaffolding, not a complete episode implementation.

## Next milestones

1. Compile and validate the opening sequence in 8bitworkshop.
2. Build the connected Sunnydale map and location transitions.
3. Add player movement and collision.
4. Render people and enemies from world state.
5. Add time progression and character schedules.
6. Connect episode event chains to interactions, discoveries and consequences.
7. Add combat, inventory, dialogue, audio and save data.

## Canon and dialogue

Preserve episode chronology, characters and canonical story outcomes. Use original game dialogue rather than reproducing television scripts verbatim.
