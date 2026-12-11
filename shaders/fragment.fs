#version 330 core

#define PI 3.141592
#define TWO_PI 6.283185
#define THREE_PI 9.424777

in float vPhase;

out vec4 FragColor;

uniform float phase;

float phaseToColor(float p)
{
    return 1.0 - abs(clamp(p, 0.0, 2.0) - 1.0);
}

void main()
{
    float p = mod(vPhase + phase, 3.0);
    FragColor = vec4(
        phaseToColor(p),
        phaseToColor(mod(p + 1.0, 3.0)),
        phaseToColor(mod(p + 2.0, 3.0)),
        1.0
    );
}
