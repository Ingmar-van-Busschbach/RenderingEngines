#version 400 core
layout (location = 0) out vec4 FragColor;
layout (location = 1) out vec4 BrightColor;
in vec2 uv;
uniform sampler2D frameBufferTexture;
uniform sampler2D brightTexture;

void main()
{
    vec3 diffuse = texture(frameBufferTexture, uv).rgb;
    vec3 bright = texture(brightTexture, uv).rgb;

    //Default render
    vec3 color = diffuse + bright;

    //Bloom only render
    //vec3 color = bright;

    float exposure = 0.8;
    float gamma = 1.0;
    vec3 toneMapped = vec3(1) - exp(-color * exposure);

    //FragColor = vec4(bright, 1.0);
    FragColor = vec4(pow(toneMapped, vec3(1.0 / gamma)),1.0);// + vec4(0,0.4,0,0);
    BrightColor = texture(brightTexture, uv);
}