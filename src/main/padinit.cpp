// Unit main/padInit: controller input and rumble.
extern int padVibrationEnable;
extern int rumphole[4][6];
extern signed char padIndexMap[4];

void padSmallRumble(int pad, float strength)
{
    if (padVibrationEnable != 0) {
        int temp = (int)(strength * 60.0f);
        int index = padIndexMap[pad];
        int *ptr = &rumphole[index][0];
        if (*ptr < temp) {
            *ptr = temp;
        }
    }
}
