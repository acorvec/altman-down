#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec3 aWorldOffset;
layout(location = 2) in vec2 aSize;
layout(location = 3) in vec4 aUV;
layout(location = 4) in vec4 aColour;
layout(location = 5) in float aRotation;
uniform float uZoom;
uniform vec2 uCameraPosition;
uniform vec2 uWindowSize;
out vec2 vUV;
out vec4 vColour;
void main()
{
    float cosA = cos(aRotation);
    float sinA = sin(aRotation);
    vec3 pos3 = vec3(
      aPos.x * cosA - aPos.y * sinA,
      aPos.x * sinA + aPos.y * cosA,
      0
   );
	vec3 size3 = vec3(aSize, 1.0);
   vec3 zoom3 = vec3(uZoom, uZoom, 1.0);
   vec3 offsetFromCamera = vec3(
      aWorldOffset.x - uCameraPosition.x,
      aWorldOffset.y - uCameraPosition.y,
      aWorldOffset.z
   );
   float aspRat = uWindowSize.x / uWindowSize.y;
   vec3 posOffset = vec3(
      offsetFromCamera.x / 8.0 * 2 / aspRat,
      offsetFromCamera.y / 8.0 * 2,
      offsetFromCamera.z
   );
   vec3 realOffset = posOffset;
   vec3 realSize = vec3(
      size3.x / 8.0 * 2 / aspRat,
      size3.y / 8.0 * 2,
      1.0
   );
	vec3 totalPos = (realOffset + (pos3 * realSize)) * zoom3;
	gl_Position = vec4(totalPos, 1.0);
	vUV = vec2(
		mix(aUV.x, aUV.z + aUV.x, aPos.x + 0.5), 
		mix(aUV.w + aUV.y, aUV.y, aPos.y + 0.5)
	);
	vColour = aColour;
}
