# Efficient Bird Foraging Algorithm

This simplified model prioritizes immediate safety, then chooses a nearby food
source, and avoids repeatedly checking places that were recently searched.

```text
INITIALIZE bird state
INITIALIZE hunger level from 0 (satiated) to 100 (very hungry)
INITIALIZE feeding threshold
INITIALIZE short-term memory of searched locations

WHILE bird is active:

    Observe surroundings once
    Identify nearby predators and potential food

    IF a predator poses an immediate threat:
        Move to the safest nearby refuge
        CONTINUE

    IF hunger is below the feeding threshold:
        Rest or perform another low-energy activity
        CONTINUE

    Filter potential food to items that are:
        edible
        reachable with current energy
        not already rejected in this observation

    IF any suitable food remains:
        Choose the closest suitable item
        Move toward it

        IF within feeding distance:
            Eat
            Lower hunger and update energy
            Update memory with the food location
    ELSE:
        Choose a nearby area that has not been searched recently

        IF such an area exists:
            Move there and search
            Add the area to short-term memory
        ELSE:
            Expand the search area or rest to conserve energy

    Remove old locations from short-term memory
    Repeat
```

Considering threats before food avoids spending time approaching food during an
immediate danger. Filtering candidates in one pass and remembering searched
locations reduces redundant checks. Real birds may use different strategies
depending on their species, learning, and environment.