// One crystal of the picture. The same layout as Uniforms in sky_renderer.cpp, by the rules of std140.
layout(std140, binding = 0) uniform Crystal {
    vec4 faces[48];  // already turned. xyz: the direction to the outside, w: the distance from the middle
    mat3 axes;       // of the crystal, turned in the same way
    vec3 paleLight;
    float time;
    vec3 deepLight;
    float variation;
    vec2 middle;  // in the picture, from -1 to 1
    vec2 size;    // of one height in the picture
    int faceCount;
    float found;  // from 0 to 1
    float fibres;
    float deep;
    float stretch;
    float starPower;
    float onFaces;
    float aroundStar;
    float window;
};
