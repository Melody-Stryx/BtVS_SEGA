# Buffy the Vampire Slayer: Sega Master System

An episodic 8-bit action-adventure project targeting the **Sega Master System**.

## Development

- IDE: [8bitworkshop](https://8bitworkshop.com/)
- 8bitworkshop platform: `sms-sms-libcv`
- Language: C (SDCC + libCV)
- Display: SMS Mode 4
- Target hardware: Sega Master System / Mark III

Open 8bitworkshop with the Sega Master System platform selected:

https://8bitworkshop.com/?platform=sms-sms-libcv

Import this repository into the IDE, or add the source files to a new SMS project.

## Project principles

- Preserve the television series' episode chronology and canonical story outcomes.
- Use original game dialogue rather than reproducing television scripts verbatim.
- Keep episode data separate from engine systems.
- Build reusable systems for exploration, dialogue, combat, inventory, and episode progression.
- Design for the Master System's actual tile, sprite, palette, memory, and audio limits.

## Current prototype

The first milestone is a bootable title / episode-introduction screen using the SMS Mode 4 text layer. Press Button 1 to advance the introduction.

## Planned structure

- `main.c`: startup, title screen, and main loop
- `episode_data.h`: episode metadata and scene text
- `README.md`: build notes and project direction

Gameplay systems and graphical assets will be added incrementally and kept modular.
