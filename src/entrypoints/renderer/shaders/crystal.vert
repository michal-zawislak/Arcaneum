#version 440

layout(location = 0) out vec2 place;

const int faceCount = 24;

layout(std140, binding = 0) uniform Crystal {
    vec4 faces[faceCount];
    vec3 paleLight;
    float time;
    vec3 deepLight;
    float angle;
    float seed;
    float aspectRatio;
};

const float crystalHeight = 860.0 / 1080.0;

// One triangle that covers the full picture. place is measured from the middle, in heights of the crystal.
void main() {
    vec2 corner = vec2(gl_VertexIndex & 1, gl_VertexIndex >> 1) * 4.0 - 1.0;
    place = corner * vec2(aspectRatio, 1.0) * 0.5 / crystalHeight;
    gl_Position = vec4(corner, 0.0, 1.0);
}
