#version 330 core

in vec3 ourColor;
in vec2 TexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;

out vec4 FragColor;

uniform float offset;

void main()
{
    vec4 base = texture(texture1, TexCoord);
    vec4 overlay = texture(texture2, TexCoord);

    vec3 color = mix(base.rgb, overlay.rgb, overlay.a);

    FragColor = vec4(color, base.a);
}
