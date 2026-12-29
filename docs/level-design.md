# Level design

The prototype has three places: a quiet hub, a first realm made of six fighting rooms, and a small home where the Tenant waits.

## What each place is for

| Place | Purpose | Time spent there | Size |
| --- | --- | --- | --- |
| Threshold | Rest, choose a scar, look into the still pool, leave again | 15 seconds in a hurry, or as long as the player likes | 20 × 18 m |
| First realm | Five fights in a row, each in one of six rooms | 1 to 2 minutes a room | 14 × 14 m to 20 × 16 m |
| The Tenant's home | The final fight, in the life Morrow lost | 3 to 5 minutes | 15 × 13 m |

Each climb picks five of the six rooms and never repeats one. After every room the player chooses between two doors, and each door shows its reward.

### How a climb gets harder

The waves depend on how far the player has come. The room only changes how those waves feel to fight.

| Fight | First wave | Second wave | Third wave | Total enemy health |
| --- | --- | --- | --- | --- |
| 1 | 3 crawlers | 2 soldiers | None | 195 |
| 2 | 2 soldiers | 4 crawlers, 1 tendril | None | 260 |
| 3 | 3 crawlers, 1 soldier | 2 soldiers, 1 tendril | None | 295 |
| 4 | 4 crawlers, 1 soldier | 3 soldiers | None | 340 |
| 5 | 5 crawlers | 2 soldiers, 1 tendril | 2 soldiers, 3 crawlers | 480 |

A new wave starts when one enemy is left, so there are never more than six alive at once. If the tendril isn't built yet, use one soldier in its place.

## Rules every room must follow

### Camera

The camera is turned 45° and looks down at 45°. It shows about 18 m of floor from side to side.

- **Far walls (north and east)** are tall and carry the scenery.
- **Near walls (south and west)** stay below 0.5 m, so they never hide a fight.
- **Exits** are always in the far walls, where the player can see them. Entrances are in the near walls.
- **Tall blocks** are 2.5 m high at most. They fade when a character is behind them.
- **Low blocks** are about 0.9 m high. They stop people but let bolts fly over.

### Measurements

| Rule | Value | Why |
| --- | --- | --- |
| Largest room | 20 × 20 m | Morrow must stay on screen in every corner |
| Door width | 3 m, never in a corner | Leaves space to Drift through |
| Clear lane from entrance to both exits | 3 m wide | Furniture never traps the player |
| Distance from entrance to an exit | 7.5 m or more | The choice of door comes after the fight |
| Floor covered by blocks | 3% to 25% | Enough to use, never a maze |
| Largest open circle | 6 m or more across | The three-hit Attack and a 4 m Drift both need space |
| Places where enemies can appear | 6 or 7 | At least 4 are always 3 m or more from Morrow |
| First wave | 5 m or more from the entrance | The player gets a moment to look around |
| Traps | 2 × 2 m, centre at least 3.5 m from any door | Nobody is hurt just by walking in |
| Tendrils | 5 m or more from the entrance, 3 m from exits | Their 5 m reach should punish position, not arrival |

## The six rooms

Each room asks the player to fight in a different way.

![Floor plans of the six rooms, drawn from the room data](rooms-map.png)

| Room | Size | Shape | What it teaches | Look for in testing |
| --- | --- | --- | --- | --- |
| Hall | 18 × 14 m | Open, with four pillars | Getting behind a shield | Players use a pillar to split two soldiers |
| Gallery | 20 × 11 m | Long, with four low walls | Lining enemies up for Special and Cast | Bolts thrown over the low walls |
| Quarry | 17 × 17 m | A ring around solid rock | Circling, and moving quietly past crawlers | Players change direction to catch a chaser |
| Court | 14 × 14 m | Small and square, with a lamp in the middle | Fighting close, with nowhere to run | Drift used to get out, not only to get in |
| Forge | 20 × 16 m | L-shaped, with three traps | Leading enemies onto traps | At least one trap kill in most fights |
| Narrows | 20 × 13 m | Two halves joined by a 4 m gap | Choosing where to stand | Players hold the gap, then regret it when a tendril appears |

## The two quiet places

### Threshold

There are no enemies here. A straight road runs from the south, where Morrow wakes, to the gate in the north. Everything else sits beside that road, so a player in a hurry can cross in a few seconds.

- **The still pool** is left of the road, so its warm light is seen on every walk past. It shows the Tenant at home.
- **The scar choice** opens where Morrow wakes, before anything else can be used.
- **The hill of bones** is on the right. It grows a little with each death, up to a limit.
- **The gate** stays dark until a scar is chosen.

### The Tenant's home

This is one room: a kitchen corner, a table, a bed, a shelf of books and two windows. A 10 m circle in the middle stays clear for the fight.

- **Furniture stands along the walls.** It stops movement but never bolts.
- **The table is set for two,** for the Tenant and Morrow's father.
- **Morrow comes in from the south** and can see the whole room before the Tenant turns round.
- **Nothing breaks in the first stage.** From the second stage, plates, chairs and the lamp can break. The windows and the bed never do.

## How a room gets approved

1. **Check it in code.** A test reads the room data and fails if any rule in the measurements table is broken. All six rooms above pass this check today, but nobody has played them yet.
2. **Play it in plain grey shapes.** Three people fight in it once each. Change the layout now, while it costs nothing.
3. **Lock the layout.** After this, blocks, doors and traps don't move without repeating steps 1 and 2.
4. **Make the finished art,** to the quality bar in Art direction. Grey shapes are only for steps 1 and 2, and are never the final look.
5. **Play it again.** The art has failed if fights take more than 20% longer than they did in grey, because something has become hard to read.
