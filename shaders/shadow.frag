#version 330 core

out vec4 FragColor;

uniform float u_HourInDegreesInClock;

uniform sampler2D u_Textures[MAX_TEXTURE_SLOTS];

in vec2 TexCoords;
flat in int TextureIndex;
in vec2 FragPos;
flat in int ShadowType;

uniform sampler2D u_PointLights;
uniform sampler2D u_SpotLights;

struct PointLight
{
    vec3 LightColor;
    vec3 LightPos;
    float Attenuation;
};

struct SpotLight
{
    vec3 LightPos;
    vec3 LightColor;
    float Attenuation;
    vec2 LightDirection;
    float InnerCutOff;
    float OuterCutOff;
};

vec3 CalculateLight(vec3 lightPos, float attenuation, vec3 lightColor,
                    float diffuseStrength, float specularStrength, vec3 color);

vec3 SumAllLights(vec3 baseColor);

PointLight FetchPointLight(int index);
SpotLight FetchSpotLight(int index);

void main()
{
    if(ShadowType == 0)
    {
        discard;
        return;
    }

    float alpha = 0.7f - SumAllLights(vec3(1.f)).r * 0.5f;

    float sunrise = smoothstep(6.f * 90.f / 12.f, 8.f * 90.f / 12.f, u_HourInDegreesInClock) * alpha;
    float sunset = alpha - smoothstep(18.f * 90.f / 12.f, 20.f * 90.f / 12.f, u_HourInDegreesInClock) * alpha;

    if(TextureIndex != 0 && SampleTexture(TextureIndex, vec2(TexCoords.x, 1 - TexCoords.y)).a <= 0.9f)
    {
        discard;
        return;
    }

    FragColor = vec4(0.f, 0.f, 0.f, sunrise * sunset * alpha);
}

vec3 CalculateLight(vec3 lightPos, float attenuation, vec3 lightColor,
                    float diffuseStrength, float specularStrength, vec3 color)
{
    vec3 lightDir = normalize(lightPos - vec3(FragPos, 0.f));

    float dist = length(lightPos - vec3(FragPos, 0.f));
    float diff = 1.0 / (1.0 + attenuation * dist * dist);
    vec3 diffuse = diff * lightColor * diffuseStrength;

    return min(color * (diffuse), vec3(1.f));
}

vec3 SumAllLights(vec3 baseColor)
{

    vec3 pointLightWeight = vec3(0.f);

    float specularStrength = 0.5f;
    float diffuseStrength = 10.f;

    for(int i = 0; i < (textureSize(u_PointLights, 0).x / 2); i++)
    {
        PointLight pointLight = FetchPointLight(i);

        if(pointLight.LightColor == vec3(0.f))
        {
            break;
        }

        pointLightWeight += CalculateLight(pointLight.LightPos, pointLight.Attenuation,
                                           pointLight.LightColor,
                                           diffuseStrength, specularStrength,
                                           baseColor);
    }


    vec3 spotLightWeight = vec3(0.f);

    for(int i = 0; i < textureSize(u_SpotLights, 0).x / 3; i++)
    {
        SpotLight spotLight = FetchSpotLight(i);

        if(spotLight.LightColor == vec3(0.f))
        {
            break;
        }

        vec2 spotLightDirection = normalize(spotLight.LightDirection);

        vec2 lightDir = vec2(normalize(spotLight.LightPos - vec3(FragPos, 0.f)));

        float theta = dot(lightDir, normalize(-spotLightDirection));
        float epsilon = spotLight.InnerCutOff - spotLight.OuterCutOff;
        float intesity = clamp((theta - spotLight.OuterCutOff) / epsilon, 0.f, 1.f);

        vec3 localSpotLightWeight = CalculateLight(spotLight.LightPos, spotLight.Attenuation,
                                                   spotLight.LightColor, 2.f, specularStrength,
                                                   baseColor);

        localSpotLightWeight = localSpotLightWeight * intesity;

        spotLightWeight += localSpotLightWeight;
    }


    return  vec3(pointLightWeight + spotLightWeight);
}

PointLight FetchPointLight(int index)
{
    int x = index * 2; // point light occupates 2 texels;

    vec4 t0 = texelFetch(u_PointLights, ivec2(x, 0), 0);
    vec4 t1 = texelFetch(u_PointLights, ivec2(x + 1, 0), 0);

    PointLight light;

    light.LightColor = t0.rgb;
    light.LightPos = vec3(t0.a, t1.r, t1.g);
    light.Attenuation = t1.b;

    return light;
}

SpotLight FetchSpotLight(int index)
{
    int x = index * 3; // spot light occupatess 3 texels

    vec4 t0 = texelFetch(u_SpotLights, ivec2(x, 0), 0);
    vec4 t1 = texelFetch(u_SpotLights, ivec2(x + 1, 0), 0);
    vec4 t2 = texelFetch(u_SpotLights, ivec2(x + 2, 0), 0);

    SpotLight light;

    light.LightColor = t0.rgb;
    light.LightPos = vec3(t0.a, t1.r, t2.b);
    light.LightDirection = t1.gb;
    light.Attenuation = t1.a;
    light.InnerCutOff = t2.r;
    light.OuterCutOff = t2.g;

    return light;
}