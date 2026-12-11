# Assignment of Computer Graphics

Github repo link: <https://github.com/MomoeQWQ/Assignment_CG>

assignment of module WM9M2, u5794301, J.C. Peng.

A first-personl small game, a forest with TRexes.

## 1.How to run

Double Click Assignment_CG.exe file, Windows 10/11 x64.

The exe loads models/, src/shaders, level.txt by relative paths, so keep them in the same folder as the exe.

File Structure:

- Assignment_CG.exe
- level.txt
- Models/
- src/shader/

## 2.Controls

- mouse: view
- WASD: move
- F: attack(rather small attack range so attack when you're close to TRex)
- I: enable/disable instancing
- N: enable/disable Normal Map
- B: enable/disable Collision Box(Debug)
- Esc: quit
- Window text shows HP, remaining TRex number and enabled state of functions
- when HP is down to 0 or TRex number is down to 0, it will display YOU LOSE or YOU WIN

## 3.Features

textured + lit level、data-driven level file（level.txt）、alpha-tested grass、vertex shader wind animation、instancing、FPS camera、skeletal animation + animation controller、AABB collision、normal mapping、sky dome

Additional: light constant buffer + Blinn-Phong、distance fog、T-rex normal map、collision box debug view

## 4.Level file format

data-driven level, supports 5 types now: static/trex/player/forest/grass

level.txt comments the parameters, their usages are easy to guess according to their names

## 5.Assets and third-party code

GEM model and GEMLoader.h and stb_image.h: provided in class

Sky: ambientCG Day Sky HDRI 063 B，CC0

Grass and Ground: open sources from <https://opengameart.org/>

Basic framework: from class coursewares

AI was only used to plan, all codes and shaders were hand-written
