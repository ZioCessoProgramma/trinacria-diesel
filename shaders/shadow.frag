#version 330 core

out vec4 FragColor;

uniform float u_HourInDegreesInClock;

uniform sampler2D u_Textures[MAX_TEXTURE_SLOTS];

in vec2 TexCoords;
flat in int TextureIndex;

void main()
{
    float sunrise = smoothstep(6.f * 90.f / 12.f, 8.f * 90.f / 12.f, u_HourInDegreesInClock) * 0.5f;
    float sunset = 0.5f - smoothstep(18.f * 90.f / 12.f, 20.f * 90.f / 12.f, u_HourInDegreesInClock) * 0.5f;

    if(SampleTexture(TextureIndex, vec2(TexCoords.x, 1 - TexCoords.y)).a <= 0.1f)
    {
        discard;
    }

    FragColor = vec4(0.f, 0.f, 0.f, sunrise * sunset);
}