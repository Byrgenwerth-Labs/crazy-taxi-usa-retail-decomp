// ps2_collision.c -- the addresses in the collision data of the arcade version, made into pointers after loading

#include "colli_index.h"

static void ps2_FixupCollisionData(Grid *grid, ColliIndex **grid_index, char *data, u32 base);
static void ps2_FixupCollisionWallData(Grid *grid, CWIndex **grid_index, char *data, u32 base);

static int Colli_Data_Number[] = { 4, 13, 7, 6, 12, 5, 2, 0, 8, 1, 3, 0, 10, 11, 9 };
static int Colli_Data_W_Number[] = { 18, 27, 21, 20, 26, 19, 16, 14, 22, 15, 17, 14, 24, 25, 23 };

/*
================
ps2_FixupLookupTable

Turns the places in the collision data, which are addresses in the arcade board's memory, into pointers. The table
has three parts: the course of the arcade version, the one of the consoles, and the places of the small games.
================
*/
void ps2_FixupLookupTable(void)
{
    u32 i;

    for (i = 0; i < 7; i++) {
        colli_lookup[i] = (u32) gpColData + (colli_lookup_set[i] - colli_lookup_set[0]);
    }

    for (i = 7; i < 14; i++) {
        colli_lookup[i] = (u32) gpColData + (colli_lookup_set[i] - colli_lookup_set[7]);
    }

    for (i = 14; i < 72; i++) {
        colli_lookup[i] = (u32) gpColData + (colli_lookup_set[i] - colli_lookup_set[14]);
    }
}

/*
================
ps2_CollisionConstructOriginal

Prepares the collision data of the arcade version's course, once after loading.
================
*/
void ps2_CollisionConstructOriginal(char *data)
{
    u32 base = colli_lookup_set[0];
    u32 offset;
    Grid grid;

    offset = colli_lookup_set[1] - base;
    grid = CollisionGrid[0];
    ps2_FixupCollisionData(&grid, (ColliIndex **) (data + offset), data, base);

    offset = colli_lookup_set[4] - base;
    grid = CollisionGrid[1];
    ps2_FixupCollisionWallData(&grid, (CWIndex **) (data + offset), data, base);
}

/*
================
ps2_CollisionConstructDC

The same for the course that the consoles have in addition.
================
*/
void ps2_CollisionConstructDC(char *data)
{
    u32 base = colli_lookup_set[7];
    u32 offset;
    Grid grid;

    offset = colli_lookup_set[8] - base;
    grid = CollisionGridDC3[0];
    ps2_FixupCollisionData(&grid, (ColliIndex **) (data + offset), data, base);

    offset = colli_lookup_set[11] - base;
    grid = CollisionGridDC3[1];
    ps2_FixupCollisionWallData(&grid, (CWIndex **) (data + offset), data, base);
}

/*
================
ps2_CollisionConstructDCM

The same for the places of the small games, which lie in one file.
================
*/
void ps2_CollisionConstructDCM(char *data)
{
    u32 i;
    u32 base = colli_lookup_set[14];
    u32 offset;
    Grid grid;

    // the tables of the arcade version's pointers hold places in colli_lookup_set here
    for (i = 0; i < 16; i++) {
        // guess: these two use the data of another place, which mustn't be changed twice
        if (i != 11 && i != 15) {
            offset = colli_lookup_set[((int *) COLLI_GlidIndexTbl)[i]] - base;
            grid = CollisionGridDCM[Colli_Data_Number[i]];
            ps2_FixupCollisionData(&grid, (ColliIndex **) (data + offset), data, base);

            offset = colli_lookup_set[((int *) COLLI_GlidIndexIKENAITbl)[i]] - base;
            grid = CollisionGridDCM[Colli_Data_W_Number[i]];
            ps2_FixupCollisionWallData(&grid, (CWIndex **) (data + offset), data, base);
        }
    }
}

/*
================
ps2_FixupCollisionData

Turns the addresses in a grid's index of the ground's triangles into pointers.
================
*/
static void ps2_FixupCollisionData(Grid *grid, ColliIndex **grid_index, char *data, u32 base)
{
    u32 i;
    u32 j;
    ColliIndex *col_index;
    Colli **colli_ptr;

    for (i = 0; i < grid->width_x * grid->width_z; i++) {
        if (*grid_index) {
            col_index = (ColliIndex *) (data + ((u32) *grid_index - base));
            *grid_index = col_index;

            colli_ptr = col_index->colli;
            for (j = 0; j < col_index->num; j++, colli_ptr++) {
                if (*colli_ptr) {
                    *colli_ptr = (Colli *) (data + ((u32) *colli_ptr - base));
                }
            }
        }

        grid_index++;
    }
}

/*
================
ps2_FixupCollisionWallData

The same for the index of the walls and poles.
================
*/
static void ps2_FixupCollisionWallData(Grid *grid, CWIndex **grid_index, char *data, u32 base)
{
    u32 i;
    u32 j;
    CWIndex *cw_index;
    ColliWall **colli_wall_ptr;

    for (i = 0; i < grid->width_x * grid->width_z; i++) {
        if (*grid_index) {
            cw_index = (CWIndex *) (data + ((u32) *grid_index - base));
            *grid_index = cw_index;

            colli_wall_ptr = cw_index->colli;
            for (j = 0; j < cw_index->num + cw_index->num_pole; j++, colli_wall_ptr++) {
                if (*colli_wall_ptr) {
                    *colli_wall_ptr = (ColliWall *) (data + ((u32) *colli_wall_ptr - base));
                }
            }
        }

        grid_index++;
    }
}
