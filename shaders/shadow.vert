#version 330 core

layout(location = 0) in vec2 a_Pos;
layout(location = 1) in int a_TextureIndex;
layout(location = 2) in vec2 a_TexCoords;
layout(location = 3) in vec4 a_Color;
layout(location = 4) in int a_MaterialIndex;
layout(location = 5) in float a_Height;
layout(location = 6) in int a_ShadowType; // 0 = None; 1 = AngleFromGround; 2 = Blob;
layout(location = 7) in float a_HeightFromGround;

uniform mat4 u_View;
uniform float u_HourInDegreesInClock;

out vec2 TexCoords;
flat out int TextureIndex;
out vec2 FragPos;
flat out int ShadowType;

void Blob();
void AngleGround();

void main()
{
    if(a_ShadowType == 2)
    {
        Blob();
    }
    else if(a_ShadowType == 1)
    {
        AngleGround();
    }
    else if(a_ShadowType == 0)
    {
        gl_Position = vec4(0.f);
    }


    TexCoords = a_TexCoords;
    TextureIndex = a_TextureIndex;
    FragPos = a_Pos;
    ShadowType = a_ShadowType;
}

void Blob()
{
    float angle = radians(u_HourInDegreesInClock);
    float groundY = a_Pos.y - a_HeightFromGround;

    vec2 pos = vec2(a_Pos.x + a_HeightFromGround / 1.1f * cos(angle),
    groundY + a_HeightFromGround  / 1.1f * sin(angle));


    gl_Position = u_View * vec4(pos, 0.f, 1.f);
}

void AngleGround()
{
    vec2 pos = vec2(a_Pos.x + a_Height / 1.1f * cos(radians(u_HourInDegreesInClock)),
    a_Pos.y + a_Height / 1.1f * sin(radians(u_HourInDegreesInClock)) / 4.f);

    gl_Position = u_View * vec4(pos, 0.f, 1.f);
}