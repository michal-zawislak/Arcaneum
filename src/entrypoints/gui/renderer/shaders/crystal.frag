#version 440

// One crystal: a regular convex body of dark glass, traced for each pixel. Light bends at its faces and is mirrored
// inside. Its own light is one star in the exact middle, and the faces at the back catch it. The steps and the numbers
// come from the function mystic() of docs/ui-prototype.html.

#extension GL_GOOGLE_include_directive : require
#include "crystal.glsl"

layout(location = 0) in vec2 place;
layout(location = 0) out vec4 fragColor;

const vec3 skyLight = vec3(0.052, 0.057, 0.070);
const float exposure = 1.12;

const int reflections = 5;
const int cracks = 3;
const float far = 1e9;

float hash(vec2 p) {
    vec3 q = fract(vec3(p.xyx) * 0.1031);
    q += dot(q, q.yzx + 33.33);
    return fract((q.x + q.y) * q.z);
}

float hash(vec3 p) {
    p = fract(p * 0.1031);
    p += dot(p, p.zyx + 31.32);
    return fract((p.x + p.y) * p.z);
}

float noise(vec2 p) {
    vec2 cell = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(hash(cell), hash(cell + vec2(1.0, 0.0)), f.x),
               mix(hash(cell + vec2(0.0, 1.0)), hash(cell + vec2(1.0, 1.0)), f.x), f.y);
}

float noise(vec3 p) {
    vec3 cell = floor(p);
    vec3 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    vec2 e = vec2(0.0, 1.0);
    return mix(mix(mix(hash(cell), hash(cell + e.yxx), f.x), mix(hash(cell + e.xyx), hash(cell + e.yyx), f.x), f.y),
               mix(mix(hash(cell + e.xxy), hash(cell + e.yxy), f.x), mix(hash(cell + e.xyy), hash(cell + e.yyy), f.x), f.y),
               f.z);
}

float clouds(vec2 p) {
    return noise(p) * 0.55 + noise(p * 2.1 + 7.0) * 0.28 + noise(p * 4.3 + 19.0) * 0.17;
}

// The part of the light that glass mirrors, by the angle at which it arrives (Schlick's approximation).
float mirroredPart(float cosine) {
    return 0.04 + 0.96 * pow(1.0 - max(cosine, 0.0), 5.0);
}

// From the turned crystal back to its own axes, so that the light keeps its place in the glass.
vec3 own(vec3 point) {
    return point * axes;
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
    return normalize(mix(faces[face].xyz, faces[neighbour].xyz, (1.0 - smoothstep(0.0, bevel, toEdge)) * 0.5));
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

float largest(vec3 colour) {
    return max(colour.r, max(colour.g, colour.b));
}

vec3 pureColour() {
    return pow(deepLight / max(largest(deepLight), 1e-3), vec3(1.35));
}

// The colour of the star's light in the glass. With more power, it goes from deep to pure, and then to pale.
vec3 glowing(float power, vec3 pure) {
    vec3 pale = paleLight / largest(paleLight);
    vec3 hot = mix(pure, pale * pale * pale, 0.72);
    return pure * mix(pure * 0.6 + 0.4, vec3(1.0), smoothstep(0.0, 1.0, power)) * power * 0.62 / (1.0 + 0.30 * power)
         + hot * max(power - 0.45, 0.0) * 0.60 / (1.0 + 0.10 * power)
         + mix(paleLight, vec3(1.0), 0.45) * max(power - 1.9, 0.0) * 0.60;
}

// Fine fibres that point away from the star. They depend on the direction and hardly on the distance, so they do not
// look like clouds.
float fibreLight(vec3 point) {
    point.y *= stretch;
    float r = length(point) + 1e-3;
    vec3 away = point / r;
    float wide = noise(away * 4.2 + variation * 37.0 + vec3(0.0, 0.0, time * 0.03) + r * 0.8);
    float middling = noise(away * 11.0 + variation * 19.0 + r * 1.7);
    float fine = noise(away * 34.0 + variation * 53.0 + r * 3.5);
    float hair = noise(away * 85.0 + variation * 71.0 + r * 7.0);
    float beam = smoothstep(0.34, 0.76, wide * 0.34 + middling * 0.38 + fine * 0.28);
    return beam * beam * (0.55 + 0.75 * fine + 0.55 * hair * hair) * 1.5 + 0.10;
}

float softLight(vec3 point) {
    float r = length(point) + 1e-3;
    vec3 w = point / r * 2.8 + point * 4.1 + variation * 37.0;
    vec3 bend = vec3(noise(w * 1.1 + 3.0), noise(w * 1.1 + 17.0), noise(w * 1.1 + 31.0)) - 0.5;
    w += bend + vec3(0.0, -time * 0.05, 0.0);

    float sum = 0.0;
    float share = 0.50;
    float fine = 0.0;
    for (int i = 0; i < 6; i++) {
        float n = noise(w);
        sum += n * share;
        if (i > 2) fine += (1.0 - abs(2.0 * n - 1.0)) * 0.33;
        share *= 0.56;
        w = w.yzx * 2.07 + bend * 0.3 + 11.0;
    }
    float flow = smoothstep(0.32, 0.85, sum);
    return flow * flow * (1.05 + 1.5 * fine * fine) + flow * 0.17;
}

float lightInGlass(vec3 point) {
    if (fibres > 0.5) return fibreLight(point);
    return softLight(point);
}

// Healed cracks: thin bent planes in the glass that catch the light. They move against the faces when the crystal
// turns, and this shows its depth.
float lightOnCracks(vec3 point, vec3 direction, float way) {
    vec3 from = own(point);
    vec3 along = own(direction);
    float light = 0.0;
    for (int i = 0; i < cracks; i++) {
        float crack = float(i) + variation * 13.0;
        vec3 normal = normalize(vec3(hash(vec2(crack, 1.0)) - 0.5,
                                     (hash(vec2(crack, 2.0)) - 0.5) * 0.9,
                                     hash(vec2(crack, 3.0)) - 0.5));
        float distance = (hash(vec2(crack, 4.0)) - 0.5) * 0.16;
        float speed = dot(normal, along);
        if (abs(speed) < 0.02) continue;
        float toCrack = (distance - dot(normal, from)) / speed;
        if (toCrack < 0.0 || toCrack > way) continue;

        vec3 meets = from + along * toCrack;
        vec3 right = normalize(cross(normal, vec3(0.3, 0.9, 0.2)));
        vec2 onPlane = vec2(dot(meets, right), dot(meets, cross(normal, right)));
        float fromStar = dot(meets, meets);
        float ragged = noise(onPlane * 26.0 + crack * 7.0) * 0.6 + noise(onPlane * 61.0 + crack * 3.0) * 0.4;
        float body = smoothstep(0.60, 0.74, ragged * 0.62 + noise(onPlane * 9.0 + crack * 5.0) * 0.55 - fromStar * 3.0);
        float rib = noise(onPlane * 150.0 + crack) * 0.6 + noise(onPlane * 70.0 + crack * 2.0) * 0.4;
        light += body * rib * rib * rib * 1.6 / (fromStar * 46.0 + 0.30) * min(1.0 / abs(speed), 2.0);
    }
    return light;
}

// The glow around the star along one way through the glass, as an exact integral.
float glowAlong(vec3 point, vec3 direction, float way) {
    float start = dot(point, direction);
    float width = sqrt(max(dot(point, point) - start * start, 0.0) + 0.0030);
    return (atan((start + way) / width) - atan(start / width)) / width * 0.0190 * starPower;
}

// How much the star lights a face from within.
float starOnFace(vec3 point, vec3 normal) {
    float squared = dot(point, point);
    float facing = max(dot(normal, point) / sqrt(squared + 1e-5), 0.0);
    return starPower * (0.18 + 0.82 * facing * facing) / pow(squared * 27.0 + 0.17, 1.55);
}

// The star itself on a straight ray, and the beams around it on the bent ray. Thus the star is in the exact middle, and
// the beams break at the faces.
vec2 starAndBeams(vec3 eye, vec3 ray, vec3 point, vec3 bentRay) {
    float toStar = length(eye - ray * dot(eye, ray));
    vec3 beside = point - bentRay * dot(point, bentRay);
    float toBeams = length(beside);
    vec2 away = beside.xy / max(length(beside.xy), 1e-4);
    float beams = pow(noise(vec3(away * 3.6, time * 0.07 + variation * 30.0)), 2.6) * 1.9
                + pow(noise(vec3(away * 9.0, time * 0.05 + variation * 50.0)), 3.0) * 0.55;
    return starPower * vec2(exp(-toStar * toStar * 14000.0) * 1.3 + exp(-toStar * 46.0) * 0.36,
                            beams * exp(-toBeams * 10.0) * 0.27 + 0.34 * exp(-toBeams * toBeams * 150.0)
                                + 0.014 / (toBeams * toBeams * 48.0 + 0.12));
}

// Follows a ray from a face through the glass, with its mirrored ways. Two lights arrive on it: the one from around the
// crystal, and the one of the star.
vec3 traceInside(vec3 point, vec3 direction, int face) {
    vec3 pure = pureColour();
    vec3 keptByGlass = mix(vec3(0.5), pure, 0.80) * 0.66 + 0.03;
    vec3 around = vec3(0.0);
    vec3 aroundRest = vec3(1.0);
    float star = 0.0;
    float starRest = 1.0;

    for (int i = 0; i < reflections; i++) {
        int next;
        float way = distanceToFace(point, direction, face, next);
        vec3 end = point + direction * way;
        float texture = lightInGlass(own(end));

        if (i < 2 && fibres > 0.5) star += starRest * lightOnCracks(point, direction, way) * starPower * 0.30 * onFaces;

        // Each face has its own share of the light. This makes cut glass sparkle.
        float share = mix(0.10, 0.06, fibres)
                    + mix(1.50, 1.62, fibres) * hash(vec2(float(next) * 3.7 + variation * 91.0, float(face) * 1.9));
        star += starRest * glowAlong(point, direction, way) * mix(0.20 + 0.60 * texture, 0.10 + 0.34 * texture, fibres)
              * aroundStar * (i == 0 ? 0.55 : 1.0);
        star += starRest * starOnFace(end, faces[next].xyz)
              * mix((0.10 + 1.10 * texture) * 0.80, (0.05 + 1.15 * texture) * 0.66, fibres) * share * share * onFaces;

        starRest *= exp(-way * deep);
        aroundRest *= pow(keptByGlass, vec3(way * 3.2));
        aroundRest *= mix(1.0, exp(-way * 3.0), window);  // the other space hides what is behind the crystal
        point = end;

        float toEdge;
        vec3 normal = bevelledNormal(point, next, 0.004, toEdge);
        star += starRest * (1.0 - smoothstep(0.0004, 0.0036, toEdge)) * (0.05 + starOnFace(point, normal) * 0.35);

        vec3 passing = vec3(0.0);
        bool allIsMirrored = false;
        for (int j = 0; j < 3; j++) {  // red, green and blue
            vec3 outside = refract(direction, -normal, 1.47 + 0.035 * float(j));
            if (dot(outside, outside) < 0.01) allIsMirrored = true;
            else passing[j] = lightAround(outside)[j];
        }
        vec3 outside = refract(direction, -normal, 1.5);
        float mirrored = allIsMirrored ? 1.0 : mirroredPart(dot(outside, normal));
        if (mirrored < 1.0) {
            around += aroundRest * (1.0 - mirrored) * min(passing, vec3(1.4)) * mix(1.05, 0.55, found);
            star += starRest * (1.0 - mirrored) * pow(max(dot(outside, normalize(vec3(0.12, -0.80, -0.45))), 0.0), 7.0)
                  * (0.22 + 0.8 * texture) * 0.60 * onFaces;
        }
        aroundRest *= mirrored * 0.96;
        starRest *= mix(0.50, 0.80, mirrored);
        if (i == 0) {
            float shift = 0.07 * hash(vec2(float(next), variation * 17.0));
            pure = normalize(mix(pure, pure.zxy, shift)) * length(pure);
        }
        if (starRest < 0.03) break;

        direction = reflect(direction, faces[next].xyz);
        face = next;
        if (mirrored < 0.5) starRest *= 0.45;
    }
    float notFound = mix(0.42, 0.26, window);
    float breath = 0.92 + 0.08 * sin(time * 0.8 + variation * 30.0);
    star *= mix(notFound, 1.0, found) * breath;
    // Only the star is white. The limit keeps the colour of the crystal on its faces.
    return around + glowing(1.55 * (1.0 - exp(-star * 0.78)), pure);
}

// The light of the glass where a ray from the eye meets it.
vec3 glass(vec3 eye, vec3 ray, vec3 point, int face, float thickness) {
    vec3 pure = pureColour();
    vec3 flatNormal = faces[face].xyz;
    float toEdge;
    vec3 normal = bevelledNormal(point, face, 0.0045, toEdge);

    vec3 light = traceInside(point, refract(ray, normal, 1.0 / 1.52), face);

    vec3 bentRay = normalize(mix(ray, refract(ray, flatNormal, 1.0 / 1.52), 0.34));
    vec2 star = starAndBeams(eye, ray, point, bentRay) * aroundStar * found * found;
    float beams = star.y * (0.72 + 0.5 * hash(vec2(float(face) * 2.3, variation * 53.0)));
    light += glowing(beams * 1.9, pure) * 0.8 + mix(paleLight, vec3(1.0), 0.6) * star.x;

    // A pale sheen on the faces that look to a lamp. The lamp is near, so the sheen fades over the face.
    vec3 mirroredRay = reflect(ray, flatNormal);
    float front = dot(mirroredRay, normalize(vec3(-0.95, 1.40, 1.45) - point * 3.1));
    float back = dot(mirroredRay, normalize(vec3(-0.62, 0.66, -0.26) - point * 0.9));
    float below = dot(mirroredRay, normalize(vec3(0.75, -0.25, 0.75) - point * 2.2));
    float sheen = pow(smoothstep(0.74, 1.0, front), 1.9) + 0.85 * pow(smoothstep(0.80, 1.0, back), 1.5);
    float uneven = 0.62 + 0.55 * clouds(point.xy * vec2(5.0, 9.0) + variation * 9.0 + float(face) * 3.0);
    float soft = sheen * uneven * mix(0.34, 0.15, window);
    vec3 sheenColour = mix(mix(vec3(0.94, 0.96, 1.0), paleLight, 0.75), pure, 0.46);

    float mirrored = mirroredPart(-dot(ray, normal));
    light = light * (1.0 - mirrored) * (1.0 - soft * 0.45)
          + min(lightAround(reflect(ray, normal)), vec3(1.5)) * mirrored * mix(1.1, 0.55, window)
          + sheenColour * soft * 0.80
          + pure * smoothstep(0.60, 0.99, below) * mix(0.08, 0.015, window);

    // The edges are thin, and bright where the star is near.
    float starlight = starOnFace(point, normal) * 0.45;
    float edgePower = mix(0.85, 1.1, found);
    float edge = (1.0 - smoothstep(0.0002, 0.0030, toEdge)) * (0.10 + 1.15 * noise(point * 9.0 + variation * 7.0));
    light += mix(pure, paleLight, min(0.34 + 0.4 * starlight, 0.9)) * edge
           * (0.045 + min(starlight, 1.2) * 0.5 * mix(0.06, 1.0, found) + sheen * 0.55) * edgePower;
    float rim = 1.0 - smoothstep(0.0, 0.05, thickness);
    light += mix(pure, paleLight, 0.45) * rim * (0.14 + min(starlight, 1.2) * 0.5 * mix(0.1, 1.0, found)) * edgePower;
    return light;
}

// From light without a limit to the colours of a screen. The curve is the ACES approximation by Krzysztof Narkowicz:
// https://knarkowicz.wordpress.com/2016/01/06/aces-filmic-tone-mapping-curve/
vec3 onScreen(vec3 light) {
    light *= exposure;
    light = (light * (2.51 * light + 0.03)) / (light * (2.43 * light + 0.59) + 0.14);
    return pow(light, vec3(1.0 / 2.2));
}

void main() {
    vec3 eye = vec3(0.0, 0.0, 3.6);
    vec3 ray = normalize(vec3(place, 0.0) - eye);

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
    if (thickness <= 0.0) discard;

    fragColor = vec4(onScreen(glass(eye, ray, eye + ray * entry, face, thickness)), 1.0);
}
