#version 400 core

layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;
in vec2 uv;
uniform sampler2D frameBufferTexture;
uniform sampler2D brightTexture;
uniform bool horizontal;
uniform float weight[10] = float[] (
0.13257210988496473,
0.12547211825325416,
0.10637324614423702,
0.0807803364458415,
0.054950071998658354,
0.033482414630815735,
0.018274544368355232,
0.008934183738147652,
0.003912384192461952,
0.001534645285746039);

void main()
{
    vec2 tex_offset = 1.0 / textureSize(brightTexture, 0);
    vec3 result = texture(brightTexture, uv).rgb * weight[0];
    if(horizontal)
    {
        for(int i = 1; i < 10; i++)
        {
            result += texture(brightTexture, uv + vec2(tex_offset.x * i, 0.0)).rgb * weight[i];
            result += texture(brightTexture, uv - vec2(tex_offset.x * i, 0.0)).rgb * weight[i];
        }
    }
    else
    {
        for(int i = 1; i < 10; i++)
        {
            result += texture(brightTexture, uv + vec2(0.0, tex_offset.y * i)).rgb * weight[i];
            result += texture(brightTexture, uv - vec2(0.0, tex_offset.y * i)).rgb * weight[i];
        }
    }
    FragColor = texture(frameBufferTexture, uv);
    BrightColor = vec4(result, 1.0);
}