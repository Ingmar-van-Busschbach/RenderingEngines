#version 400 core
out vec4 FragColor;
in vec2 uv;
uniform sampler2D frameBufferTexture;

void main()
{
    vec4 diffuse = texture(frameBufferTexture, uv);
    FragColor = vec4(diffuse.r, diffuse.g, diffuse.b, 1) + vec4(0,0.4,0,0);
}