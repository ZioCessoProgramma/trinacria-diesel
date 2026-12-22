#version 330 core

out vec4 FragColor;

uniform float u_HourInDegreesInClock;
//uniform int u_IsAm;

void main()
{
    float sunrise = smoothstep(6.f * 90.f / 12.f, 8.f * 90.f / 12.f, u_HourInDegreesInClock) * 0.5f;
    float sunset = 0.5f - smoothstep(18.f * 90.f / 12.f, 20.f * 90.f / 12.f, u_HourInDegreesInClock) * 0.5f;

    FragColor = vec4(0.f, 0.f, 0.f, sunrise * sunset);
}