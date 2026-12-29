# Instructions for AI agents

Unburied is an action roguelike made in Unreal Engine 5. This repository builds its prototype. Each ticket is a GitHub issue, and the ticket number is the issue number.

## Rules for the AI

1. Work on one ticket at a time. Start it only when every ticket it waits for is done.
2. Build only what the ticket says. Leave out everything under "Not included".
3. Write a test for each "Done when" line, except lines that start with "Human check". Leave those for a person.
4. Write gameplay in C++. Do not put logic in Blueprints, because they are binary files that cannot be reviewed or merged as text.
5. Avoid new .uasset and .umap files. If a ticket needs one, make it with a script in Tools, or list the exact steps for a person to do in the editor.
6. Put every number in Content/Data and every displayed name in Content/Data/Text.csv. Never write them in code.
7. Run Tools/Build.bat and Tools/Test.bat before you call a ticket done. If you cannot run Unreal Engine, say so, and do not claim that the ticket works.
8. Do not change a number in a ticket to make a test pass. Say what conflicts, and stop.
9. If a ticket can be read in two ways, ask before building.
10. Work on a branch named after the issue, and open a pull request that says "Closes #" and its number. Include a short note: what changed, how to try it, and anything a person must check.

**Units:** tickets use metres, seconds and health points. Unreal measures in centimetres, so 1 metre in a ticket is 100 units in the engine. **Tools:** Unreal Engine 5 with C++, on Windows. All numbers are starting points for testing.

**Words used:** Morrow is the player's character. A climb is one attempt. The Threshold is the place Morrow returns to. A scar is the lasting mark of the last death. The Tenant is the final boss, living in Morrow's body.

**Priority:** P0 is needed for the prototype test. P1 can be dropped if time is short.


## Order of work

| Ticket | Title | Part | Who | Priority | Points | Waits for |
| --- | --- | --- | --- | --- | --- | --- |
| #1 | Create the Unreal project and repository | Foundations | AI, then human check | P0 | 3 | Nothing |
| #2 | Make fights repeatable for tests | Foundations | AI | P0 | 3 | #1 |
| #3 | Load every game number from data files | Foundations | AI | P0 | 2 | #1 |
| #4 | Keep every displayed name and line in one text file | Foundations | AI | P0 | 1 | #1 |
| #5 | Read keyboard, mouse and gamepad input | Foundations | AI | P0 | 3 | #2 |
| #6 | Show the world from a fixed isometric camera | Foundations | AI, then human check | P0 | 2 | #2 |
| #7 | Move Morrow around a room | Player combat | AI | P0 | 2 | #3, #5, #6 |
| #8 | Set up health, abilities and causes of damage | Player combat | AI | P0 | 5 | #2, #3 |
| #9 | Add the sword's three-hit Attack | Player combat | AI, then human check | P0 | 3 | #7, #8 |
| #10 | Add the sword's Special | Player combat | AI, then human check | P0 | 2 | #9 |
| #11 | Add Drift | Player combat | AI, then human check | P0 | 3 | #9 |
| #12 | Add Cast | Player combat | AI | P0 | 2 | #8, #7 |
| #13 | Make the sword stronger near death | Player combat | AI | P1 | 1 | #9, #10 |
| #14 | Show health, charges and room progress | Player combat | AI | P0 | 2 | #8, #11, #12 |
| #15 | Give enemies a shared, readable way to attack | Enemies and rooms | AI | P0 | 3 | #8, #7 |
| #16 | Add the shielded soldier | Enemies and rooms | AI, then human check | P0 | 3 | #15, #9 |
| #17 | Add the crawler that hunts by sound | Enemies and rooms | AI, then human check | P0 | 3 | #15, #11 |
| #18 | Add the tendril that grabs from the dark | Enemies and rooms | AI, then human check | P1 | 2 | #15, #11 |
| #19 | Add floor traps | Enemies and rooms | AI | P0 | 2 | #8, #7 |
| #20 | Run an encounter from start to finish | Enemies and rooms | AI | P0 | 3 | #16, #17 |
| #21 | Let the player choose the next door by its reward | Enemies and rooms | AI | P0 | 2 | #20 |
| #22 | Link the rooms into one climb | Enemies and rooms | AI | P0 | 3 | #20, #21 |
| #23 | Save progress between climbs | Scars | AI | P0 | 2 | #2 |
| #24 | Turn the killing blow into a scar | Scars | AI | P0 | 2 | #8, #23 |
| #25 | Let the player choose which scar to carry | Scars | AI, then human check | P0 | 2 | #24, #4 |
| #26 | Add the Clean Cut scar | Scars | AI | P0 | 1 | #24, #9, #12 |
| #27 | Add the Ragged scar | Scars | AI | P0 | 1 | #24 |
| #28 | Add the Broken Bone scar | Scars | AI | P0 | 1 | #24, #11, #19 |
| #29 | Build the Tenant's first fight | The Tenant | AI, then human check | P0 | 5 | #15, #22 |
| #30 | Drain health on Earth without killing | The Tenant | AI | P1 | 1 | #29 |
| #31 | Count wins and show the first scene at home | The Tenant | AI | P0 | 2 | #29, #23, #4 |
| #32 | Let the Tenant learn a counter | The Tenant | AI, then human check | P0 | 3 | #31 |
| #33 | Build a small Threshold with the still pool | The Tenant | AI, then human check | P0 | 3 | #25, #31, #4 |
| #34 | Make the Tenant repeat Morrow's words | The Tenant | AI | P1 | 2 | #32, #33 |
| #35 | Record what happens in each climb | Testing the idea | AI | P0 | 2 | #22, #25, #32 |
| #36 | Add tools to jump to any situation | Testing the idea | AI | P0 | 2 | #28, #32 |
| #37 | Add basic accessibility settings | Testing the idea | AI, then human check | P1 | 3 | #5, #14, #12 |
| #38 | Play a hundred climbs automatically | Testing the idea | AI | P1 | 3 | #22, #26, #27, #28, #32 |
| #39 | Tune how the fighting feels | Testing the idea | Human | P0 | 3 | #16, #17, #19, #21, #36 |
| #40 | Test with ten players and decide what is next | Testing the idea | Human | P0 | 5 | #33, #35, #39 |
