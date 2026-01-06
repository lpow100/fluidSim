#ifndef GRID_H
#define GRID_H

#define W 128
#define H 128

float velX[W][H];
float velY[W][H];

float velX0[W][H];
float velY0[W][H];

float density[W][H];
float density0[W][H];

float pressure[W][H];
float divergence[W][H];

void step(float dt)
{
    addGravity(dt);
    advectVelocity(dt);
    project();          // remove divergence
    advectDensity(dt);
}

void addGravity(float dt)
{
    for (int i = 0; i < W; i++)
        for (int j = 0; j < H; j++)
            velY[i][j] -= 9.8f * dt;
}

void advectVelocity(float dt)
{
    for (int i = 0; i < W; i++)
    for (int j = 0; j < H; j++)
    {
        float x = i - velX[i][j] * dt;
        float y = j - velY[i][j] * dt;

        velX0[i][j] = sample(velX, x, y);
        velY0[i][j] = sample(velY, x, y);
    }

    swap(velX, velX0);
    swap(velY, velY0);
}

void computeDivergence()
{
    for (int i = 1; i < W-1; i++)
    for (int j = 1; j < H-1; j++)
    {
        divergence[i][j] =
            (velX[i+1][j] - velX[i-1][j] +
             velY[i][j+1] - velY[i][j-1]) * 0.5f;
        pressure[i][j] = 0;
    }
}

void solvePressure()
{
    for (int k = 0; k < 40; k++)   // iterations
    {
        for (int i = 1; i < W-1; i++)
        for (int j = 1; j < H-1; j++)
        {
            pressure[i][j] =
                (pressure[i+1][j] + pressure[i-1][j] +
                 pressure[i][j+1] + pressure[i][j-1]
                 - divergence[i][j]) / 4.0f;
        }
    }
}

void subtractPressure()
{
    for (int i = 1; i < W-1; i++)
    for (int j = 1; j < H-1; j++)
    {
        velX[i][j] -= (pressure[i+1][j] - pressure[i-1][j]) * 0.5f;
        velY[i][j] -= (pressure[i][j+1] - pressure[i][j-1]) * 0.5f;
    }
}

void project()
{
    computeDivergence();
    solvePressure();
    subtractPressure();
}

void advectDensity(float dt)
{
    for (int i = 0; i < W; i++)
    for (int j = 0; j < H; j++)
    {
        float x = i - velX[i][j] * dt;
        float y = j - velY[i][j] * dt;

        density0[i][j] = sample(density, x, y);
    }

    swap(density, density0);
}


#endif