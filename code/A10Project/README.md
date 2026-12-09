# A10 Project: A Walking Minecraft Avatar (Hierarchical Models)

**Calvin Becker. CSCI 375, Fall 2026. Option A: a new feature.**

## What I added

I added **hierarchical models** to the engine. A model is built from parts that are
attached to other parts, so moving a parent moves all of its children with it.

To demonstrate it, the scene shows my own Minecraft character, made from my skin.
It walks in a circle on a grass floor under a daytime sky. As it walks, its arms
and legs swing from its shoulders and hips, and its head looks left and right.
The whole character moves around the circle by changing only one transform, the
body's. The head, arms, and legs follow because they are the body's children.

## How it works

### The model

I built the character in [Blockbench](https://www.blockbench.net/) from my own
skin and exported it as an OBJ. The file contains each body part (head, body, two
arms, two legs) followed by its outer "overlay" layer. I load only the six body
parts (mesh numbers 0, 2, 4, 6, 8, 10), each as its own `TexturedMesh`, so each
one can be transformed separately.

All six parts were modeled in the **same coordinate space**: the origin is on the
ground between the feet, and one skin pixel is 1/16 of a unit. Because of that, a
part's own transform only needs to describe how it rotates about its joint.

### Joints

Each part is a `Joint`, which holds a `Mesh*`, a **pivot** (the joint it rotates
about), a rotation **axis**, a current **angle**, and a list of **children**. The
body is the root. The head, arms, and legs are its children.

| Part | Pivot (Blockbench pixels) | Pivot (model units) | Rotates about |
|---|---|---|---|
| Head | neck (0, 24, 0) | (0, 1.5, 0) | y (looks around) |
| Right / left arm | shoulders (±5, 22, 0) | (±0.3125, 1.375, 0) | x (swings) |
| Right / left leg | hips (±1.9, 12, 0) | (±0.11875, 0.75, 0) | x (swings) |

### The math

A part has to rotate about its joint, not about the origin. Its local transform
moves the joint to the origin, rotates, and moves the joint back:

```
local = T(pivot) · R(angle, axis) · T(−pivot)
world = parentWorld · local
```

The second line is what makes this a hierarchy. Each part's world transform is
built on top of its parent's, so the parent's motion is carried down to every
child.

**Worked example.** Take the right arm, with the shoulder at P = (5, 22, 0) in
pixels, swinging 90° about x. The center of the bottom of the arm starts at
(6, 12, 0). Step by step:

1. T(−P) moves the shoulder to the origin. The point becomes (1, −10, 0).
2. R rotates it 90° about x. The point becomes (1, 0, −10).
3. T(P) moves the shoulder back. The point becomes (6, 22, −10).

The hand ends up at shoulder height, pointing straight out. The shoulder itself
maps to itself, which is how you can tell the pivot is right.

### Animation

Every frame, `MyScene::update`:

1. sets the joint angles for the walk cycle. Each arm swings ±30° opposite the
   leg on its own side, following `sin(5t)`. The head turns ±25°.
2. builds a single **placement** transform for the whole character. It puts the
   character on a circle of radius 5, turns it to face its direction of travel
   (`180° − θ`), and scales it to 6 units tall.
3. calls `updateJoint(body, placement)`. That call recursively computes and sets
   the world transform of every part.

In my Processing project for an earlier class, `push()` and `pop()` kept track of
the parent's matrix for me. Our engine has no matrix stack, so here passing
`parentWorld` down the recursion does the same job explicitly.

## Where to look in the code

- **`MyScene.hpp`**: the `Joint` struct, and the six joints that are `MyScene` members.
- **`MyScene.cpp`**:
  - constructor: loads the avatar parts, sets nearest-neighbor filtering, builds the joint tree, and adds the lights and floor
  - `MyScene::update`: the walk cycle and the walk around the circle
  - `MyScene::updateJoint`: the hierarchy itself
- **`Mesh.hpp` / `Mesh.cpp`**: new `setWorld`. A hierarchy replaces each part's
  world transform every frame instead of moving it relative to where it was.
- **`Main.cpp`**: `updateScene` calls `MyScene::update`, and the background is now
  a sky blue.
- **`models/MineCraftSkin/`**: the avatar OBJ, MTL, and skin. **`models/quad/quad.obj`**:
  a 1×1 square I wrote by hand for the floor.

## Why it's interesting

Almost every animated character in films and games is a hierarchy, usually called
a skeleton or rig. Each joint is stored relative to its parent, so animators only
set joint angles, and moving the root moves the whole character. The pivot math
here is the core of that idea. It also uses the Part 1 work: the skin is a
texture loaded from the model's MTL file, and the material values (Ka, Kd, Ks,
Ns) come from that file too.

## Problems I ran into

- **Assimp merged my body parts.** Blockbench's object names had spaces
  (`Right Arm Layer`). Assimp read only the first word of each name and merged
  objects with the same first word, so it found 5 meshes instead of 12. I renamed
  the objects to `Right_Arm_Layer` and so on.
- **The character was very dark.** Blockbench's MTL had no `Ka` or `Kd`, so my
  Material constructor correctly used the defaults (0.2 / 0.8), and the texture
  was multiplied by those. Adding `Ka 1 1 1` and `Kd 1 1 1` to the MTL fixed it
  with no code changes.
- **A blurry skin.** Minecraft skins are 64×64 pixel art. I set the texture's
  filters to `GL_NEAREST` so each skin pixel stays a sharp square.

## Limitations

- The overlay layers (hat, jacket, and so on) are not loaded. My skin uses only a
  few overlay pixels, and drawing those layers correctly would require alpha
  blending or discarding transparent fragments.
- There are no elbows or knees, the same as in Minecraft, so each limb is a single
  part.

## Controls

There are no new keys. The camera controls are unchanged: **W/A/S/D** move,
**C/F** move down/up, **dragging the mouse** turns, and **the scroll wheel** zooms.

## Resources

- Lectures 14 and 15 (hierarchical models).
- [Blockbench](https://www.blockbench.net/), the free model editor I used to build
  and export the avatar.
- The skin is my own. The floor model is one I wrote by hand. The crate model and
  its textures (now commented out of the scene) came with the assignment.
