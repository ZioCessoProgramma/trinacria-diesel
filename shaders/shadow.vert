#version 330 core

layout(location = 0) in vec2 a_Pos;
layout(location = 1) in int a_TextureIndex;
layout(location = 2) in vec2 a_TexCoords;
layout(location = 3) in vec4 a_Color;
layout(location = 4) in int a_MaterialIndex;
layout(location = 5) in float a_Height;

uniform mat4 u_View;
uniform float u_HourInDegreesInClock;

void main()
{
    /*vec2 pos = vec2(a_Pos.x + a_Height / 1.1f * cos(radians(u_HourInDegreesInClock)),
        a_Pos.y + a_Height / 1.1f * sin(radians(u_HourInDegreesInClock)) / 4.f);

    gl_Position = u_View * vec4(pos, 0.f, 1.f);*/

    float heightFromGround = 0.8f;

    float angle = radians(u_HourInDegreesInClock);
    float groundY = a_Pos.y - heightFromGround;

    vec2 pos = vec2(a_Pos.x + heightFromGround / 1.1f * cos(angle),
    groundY + heightFromGround / 1.1f * sin(angle));

    gl_Position = u_View * vec4(pos, 0.0, 1.f);
}