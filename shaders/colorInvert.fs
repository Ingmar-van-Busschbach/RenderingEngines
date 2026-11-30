#version 400 core
layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;
in vec2 uv;
uniform sampler2D frameBufferTexture;
uniform sampler2D brightTexture;

void main()
{
    vec4 diffuse = texture(frameBufferTexture, uv);
    FragColor = vec4(1) - vec4(diffuse.r, diffuse.g, diffuse.b, 0);
    BrightColor = texture(brightTexture, uv);
}