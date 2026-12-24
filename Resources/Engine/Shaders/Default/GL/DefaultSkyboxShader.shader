#version 330 core

#include <TDEngine2Globals.inc>

#define VERTEX_ENTRY main
#define PIXEL_ENTRY main


#program vertex

layout (location = 0) in vec4 inPos;

out vec3 VertOutUV;

void main(void)
{
	mat4 viewMat = ViewMat;
	viewMat[3][0] = 0.0;
	viewMat[3][1] = 0.0;
	viewMat[3][2] = 0.0;

	vec4 viewPos = viewMat * inPos;

	// \note Skybox is independent of camera's projection type and scale. Use a fixed perspective projection instead.
	float aspect = ProjMat[1][1] / ProjMat[0][0];

	gl_Position = vec4(viewPos.x / aspect, viewPos.y, viewPos.z, viewPos.z);
	VertOutUV = inPos.xyz;
}

#endprogram


#program pixel

in vec3 VertOutUV;

out vec4 FragColor;

uniform samplerCube SkyboxTexture;

void main(void)
{
	FragColor = GammaToLinear(texture(SkyboxTexture, VertOutUV));
}

#endprogram
