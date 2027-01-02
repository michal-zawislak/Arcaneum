#version 440

#extension GL_GOOGLE_include_directive : require
#include "crystal.glsl"

layout(location = 0) out vec2 place;

// A rectangle with some space around the crystal. place is measured from the middle, in heights of the crystal.
void main() {
    const float reach = 0.62;
    place = (vec2(gl_VertexIndex & 1, gl_VertexIndex >> 1) * 2.0 - 1.0) * reach;
    gl_Position = vec4(middle + place * size, 0.0, 1.0);
}
