#version 330 core

#define PI 3.141592
#define TWO_PI 6.283185
#define THREE_PI 9.424777

in float vPhase;

out vec4 FragColor;

uniform float phase;

void main()
{
    float xPhase = mod(vPhase + phase, THREE_PI);
    float yPhase = mod(vPhase + PI + phase, THREE_PI);
    float zPhase = mod(vPhase + TWO_PI + phase, THREE_PI);
    FragColor = vec4(
        xPhase < TWO_PI ? (1 - cos(xPhase)) / 2.0 : 0,
        yPhase < TWO_PI ? (1 - cos(yPhase)) / 2.0 : 0,
        zPhase < TWO_PI ? (1 - cos(zPhase)) / 2.0 : 0,
        1.0
    );
}
