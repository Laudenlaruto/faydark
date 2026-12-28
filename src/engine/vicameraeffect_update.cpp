// VICameraEffect: Update. The class is partial.

class VICameraEffect {
public:
    void Update(float seconds);

    int on;                     // 0x00
    int f4;
    float fade;                 // 0x08
    float fadeTo;               // 0x0C
    float fadeSpeed;            // 0x10: 0 when it is there
    int unknown14[6];
    float progress;             // 0x2C
    float speed;                // 0x30
};

void VICameraEffect::Update(float seconds)
{
    if (speed != 0.0f) {
        progress += speed * seconds;
        if (speed > 0.0f) {
            if (progress >= 1.0f) {
                progress = 1.0f;
                speed = 0.0f;
            }
        } else if (progress <= 0.0f) {
            progress = 0.0f;
            speed = 0.0f;
        }
    }
    if (on && fadeSpeed != 0.0f) {
        fade += fadeSpeed * seconds;
        if (fadeSpeed > 0.0f) {
            if (fade >= fadeTo) {
                fade = fadeTo;
                fadeSpeed = 0.0f;
            }
        } else {
            if (fade <= fadeTo) {
                fade = fadeTo;
                fadeSpeed = 0.0f;
            }
        }
    }
}
