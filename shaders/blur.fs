#version 400 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;
in vec2 uv;
uniform sampler2D frameBufferTexture;
uniform sampler2D brightTexture;
uniform bool horizontal;
uniform float weight[5] = float[] (0.227027, 0.1945946, 0.1216216, 0.054054, 0.016216);

void main()
{
    vec2 tex_offset = 1.0 / textureSize(brightTexture, 0);
    vec3 result = texture(brightTexture, uv).rgb * weight[0];
    if(horizontal)
    {
        for(int i = 1; i < 5; i++)
        {
            result += texture(brightTexture, uv + vec2(tex_offset.x * i, 0.0)).rgb * weight[i];
            result += texture(brightTexture, uv - vec2(tex_offset.x * i, 0.0)).rgb * weight[i];
        }
    }
    else
    {
        for(int i = 1; i < 5; i++)
        {
            result += texture(brightTexture, uv + vec2(0.0, tex_offset.y * i)).rgb * weight[i];
            result += texture(brightTexture, uv - vec2(0.0, tex_offset.y * i)).rgb * weight[i];
        }
    }
    FragColor = texture(frameBufferTexture, uv);
    BrightColor = vec4(result, 1.0);
}