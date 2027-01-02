#version 440

// One crystal in front of the sky: a regular convex body of glass, traced for each pixel. Light bends at the faces, is
// mirrored inside, and splits a little into colours. The steps and the numbers come from the crystal shader of
// docs/ui-prototype.html, with these differences for smooth edges without stripes:
// - Each pixel is the mean of some looks, each at its own place in the pixel. The looks bend red, green and blue a
//   little differently, and together they fill the gaps between the three colours.
// - The split into colours is half as strong.
// - The glass becomes a full mirror slowly and not with a jump.

layout(location = 0) in vec2 place;
layout(location = 0) out vec4 fragColor;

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

const vec3 skyLight = vec3(0.052, 0.057, 0.070);
const float skyDimness = 0.20;
const float lightInside = 0.45;
const float exposure = 1.12;
const vec3 refractions = vec3(1.453, 1.468, 1.483);  // of red, green and blue

const int looks = 8;
const int reflections = 5;
const float far = 1e9;

float hash(vec2 p) {
    vec3 q = fract(vec3(p.xyx) * 0.1031);
    q += dot(q, q.yzx + 33.33);
    return fract((q.x + q.y) * q.z);
}

float noise(vec2 p) {
    vec2 cell = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(cell), hash(cell + vec2(1.0, 0.0)), f.x),
               mix(hash(cell + vec2(0.0, 1.0)), hash(cell + vec2(1.0, 1.0)), f.x), f.y);
}

float clouds(vec2 p) {
    return noise(p) * 0.55 + noise(p * 2.1 + 7.0) * 0.28 + noise(p * 4.3 + 19.0) * 0.17;
}

// How far a ray goes inside the crystal until it meets a face.
float distanceToFace(vec3 origin, vec3 direction, int from, out int face) {
    float nearest = far;
    face = 0;
    for (int i = 0; i < faceCount; i++) {
        if (i == from) continue;
        float speed = dot(faces[i].xyz, direction);
        if (speed > 1e-5) {
            float way = (faces[i].w - dot(faces[i].xyz, origin)) / speed;
            if (way < nearest) {
                nearest = way;
                face = i;
            }
        }
    }
    return max(nearest, 0.0);
}

// A face has a fine polished bevel at its edges: there, the normal turns to the neighbour.
vec3 bevelledNormal(vec3 point, int face, float bevel, out float toEdge) {
    toEdge = far;
    int neighbour = face;
    for (int i = 0; i < faceCount; i++) {
        if (i == face) continue;
        float cosine = dot(faces[i].xyz, faces[face].xyz);
        float way = (faces[i].w - dot(faces[i].xyz, point)) / sqrt(max(1.0 - cosine * cosine, 1e-4));
        if (way < toEdge) {
            toEdge = way;
            neighbour = i;
        }
    }
    toEdge = max(toEdge, 0.0);
    return normalize(mix(faces[face].xyz, faces[neighbour].xyz, smoothstep(bevel, 0.0, toEdge) * 0.5));
}

// The light around the crystal: the sky, a tall cold light at the left, a weak one in the colour of the crystal at the
// right, and a small one above.
vec3 lightAround(vec3 direction) {
    float left = dot(direction, normalize(vec3(-0.66, 0.50, 0.56)));
    float right = dot(direction, normalize(vec3(0.78, 0.10, -0.62)));
    float above = dot(direction, normalize(vec3(0.12, 0.95, 0.28)));
    return skyLight * 0.42
         + vec3(0.86, 0.94, 1.0) * (smoothstep(0.90, 0.975, left) * 2.0 + smoothstep(0.55, 1.0, left) * 0.035)
         + mix(deepLight, paleLight, 0.5) * smoothstep(0.80, 0.99, right) * 0.55
         + vec3(0.9, 0.95, 1.0) * smoothstep(0.95, 0.995, above) * 0.9;
}

// The light in the crystal: a thin flame on the axis, and slow veils that turn with the crystal.
vec3 glow(vec3 point) {
    float toAxis = dot(point.xz, point.xz);
    float y = point.y;
    float flame = exp(-toAxis * 3600.0) * 6.5 + exp(-toAxis * 420.0) * 0.40;
    float flameHeight = smoothstep(-0.48, -0.22, y) * smoothstep(0.40, -0.10, y);

    float s = sin(angle);
    float c = cos(angle);
    vec2 turned = vec2(point.x * c - point.z * s, point.x * s + point.z * c);
    float drift = clouds(vec2(turned.y * 8.0, y * 4.0 + time * 0.05)) * 1.4;
    float veil = pow(clouds(vec2(turned.x * 9.0 + turned.y * 7.0 + seed * 30.0, y * 5.0 - time * 0.10) + drift), 3.0) * 2.4;
    float veilHeight = smoothstep(-0.5, -0.2, y) * (1.0 - smoothstep(0.1, 0.5, y) * 0.6);

    vec3 colour = mix(mix(paleLight, deepLight, 0.35), deepLight, smoothstep(-0.36, 0.10, y));
    return colour * (flame * flameHeight * mix(0.22, 2.1, lightInside) + veil * veilHeight * mix(0.22, 1.0, lightInside));
}

// Follows a ray from a face through the glass, with its mirrored ways.
vec3 traceInside(vec3 point, vec3 direction, float refraction, int face) {
    vec3 keptByGlass = mix(vec3(1.0), deepLight / max(max(deepLight.r, deepLight.g), deepLight.b), 0.50) * 0.62;
    vec3 light = vec3(0.0);
    vec3 rest = vec3(1.0);
    for (int i = 0; i < reflections; i++) {
        int next;
        float way = distanceToFace(point, direction, face, next);
        for (int j = 0; j < 3; j++) {
            light += rest * glow(point + direction * way * (float(j) + 0.5) / 3.0) * way * 0.9;
        }
        rest *= pow(keptByGlass, vec3(way * 3.4));
        point += direction * way;

        float toEdge;
        vec3 normal = bevelledNormal(point, next, 0.009, toEdge);
        vec3 outside = refract(direction, -normal, refraction);
        bool allIsMirrored = dot(outside, outside) < 0.01;
        float mirrored = allIsMirrored ? 1.0 : 0.04 + 0.96 * pow(1.0 - max(dot(outside, normal), 0.0), 5.0);
        if (mirrored < 1.0) light += rest * (1.0 - mirrored) * lightAround(outside) * 0.85;
        rest *= mirrored;
        if (max(rest.r, max(rest.g, rest.b)) < 0.02) break;

        direction = reflect(direction, faces[next].xyz);
        face = next;
    }
    return light;
}

// The light of the glass where a ray from the eye meets it.
vec3 glass(vec3 point, vec3 ray, vec3 refraction, int face, float thickness) {
    float toEdge;
    vec3 normal = bevelledNormal(point, face, 0.0085, toEdge);

    vec3 light;
    for (int i = 0; i < 3; i++) {
        light[i] = traceInside(point, refract(ray, normal, 1.0 / refraction[i]), refraction[i], face)[i];
    }
    float mirrored = 0.04 + 0.96 * pow(1.0 - max(-dot(ray, normal), 0.0), 5.0);
    mirrored *= smoothstep(0.0, 0.05, thickness) * 0.75 + 0.25;
    light = light * (1.0 - mirrored) + min(lightAround(reflect(ray, normal)), vec3(1.7)) * mirrored * 1.15;
    light += mix(paleLight, vec3(1.0), 0.5) * smoothstep(0.010, 0.0, toEdge) * 0.05;
    light /= 1.0 + max(max(light.r, max(light.g, light.b)) - 1.6, 0.0) * 0.45;
    return light * mix(0.80, 1.0, lightInside);
}

// From light without a limit to the colours of a screen. The curve is the ACES approximation by Krzysztof Narkowicz:
// https://knarkowicz.wordpress.com/2016/01/06/aces-filmic-tone-mapping-curve/
vec3 onScreen(vec3 light) {
    light *= exposure;
    light = (light * (2.51 * light + 0.03)) / (light * (2.43 * light + 0.59) + 0.14);
    return pow(light, vec3(1.0 / 2.2));
}

// The light that the eye sees at one point of the picture.
vec3 look(vec2 at, vec3 refraction) {
    vec3 eye = vec3(0.0, 0.0, 3.6);
    vec3 ray = normalize(vec3(at, 0.0) - eye);

    float entry = -far;
    float exit = far;
    int face = -1;
    for (int i = 0; i < faceCount; i++) {
        float speed = dot(faces[i].xyz, ray);
        float way = (faces[i].w - dot(faces[i].xyz, eye)) / speed;
        if (speed >= 0.0) {
            exit = min(exit, way);
        } else if (way > entry) {
            entry = way;
            face = i;
        }
    }
    float thickness = exit - entry;
    return thickness > 0.0 ? glass(eye + ray * entry, ray, refraction, face, thickness) : skyLight * skyDimness;
}

void main() {
    vec2 pixel = vec2(dFdx(place.x), dFdy(place.y));
    float gap = refractions.g - refractions.r;
    vec3 colour = vec3(0.0);
    for (int i = 0; i < looks; i++) {
        // The R2 sequence by Martin Roberts fills the pixel evenly:
        // https://extremelearning.com.au/unreasonable-effectiveness-of-quasirandom-sequences/
        vec2 inPixel = fract(0.5 + float(i + 1) * vec2(0.7548776662, 0.5698402910)) - 0.5;
        float inGap = (float(i) + 0.5) / float(looks) - 0.5;
        colour += onScreen(look(place + inPixel * pixel, refractions + inGap * gap));
    }
    fragColor = vec4(colour / float(looks), 1.0);
}
