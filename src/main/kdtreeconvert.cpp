// convertMax and convertMin (unit main/kdtreeGo): a float bound as a whole number for the k-d tree.
extern "C" double ceil(double x);
extern "C" double floor(double x);

extern int deathproblem;        // set when something went out of range

// Rounded up; out-of-range values (beyond about 2 billion) raise deathproblem.
int convertMax(float x)
{
    if (x > 2000000000.0f || x < -2000000000.0f)
        deathproblem = 1;
    return (int)ceil(x);
}

// Rounded down.
int convertMin(float x)
{
    if (x > 2000000000.0f || x < -2000000000.0f)
        deathproblem = 1;
    return (int)floor(x);
}
