#version 460 core
in vec2 vUV;
in vec4 vColour;
out vec4 FragColor;
uniform sampler2D uTexture;
void main()
{
	vec4 colour = texture(uTexture, vUV) * vColour;
	if (colour.a == 0.0) {
		discard;
	}
	FragColor = colour;
}
