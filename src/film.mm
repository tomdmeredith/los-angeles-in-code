#import <ImageIO/ImageIO.h>
#import <CoreGraphics/CoreGraphics.h>
#import <Metal/Metal.h>
#import <Foundation/Foundation.h>
#include <simd/simd.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>
#include <chrono>
using namespace std;
using P = simd_float3;
using Q = simd_float4;
P X = {1, 0, 0}, Y = {0, 1, 0}, Z = {0, 0, 1}, O = {0, 0, 0};
const float PI = M_PI, tau = 2 * PI;
P unit(P a) {
    return simd_normalize(a);
}
P crossp(P a, P b) {
    return simd_cross(a, b);
}
float sat(float v) {
    return clamp(v, 0.f, 1.f);
}
float ease(float v) {
    v = sat(v);
    return v * v * (3 - 2 * v);
}
float ramp(float a, float b, float t) {
    return ease((t - a) / (b - a));
}
float randf(int n) {
    uint32_t x = n;
    x ^= x >> 16;
    x *= 0x7feb352d;
    x ^= x >> 15;
    x *= 0x846ca68b;
    x ^= x >> 16;
    return (x & 0xffffff) / 16777216.f;
}
P polar(float a) {
    return X * cosf(a) + Y * sinf(a);
}
struct Cam {
    P eye, r, u, f, sun, sx, sy, center, lamp;
    Q par, atmo, misc, light, day, points, boulevard[48];
} a;
struct V {
    P p, n, c;
    Q m, dist;
};
struct Mat {
    P c;
    float metal = 0, rough = .45, glow = 0, k = 0;
};
Mat gold = {{.88, .45, .11}, .91, .26}, brass = {{.62, .24, .058}, .79, .3},
    dark = {{.026, .045, .052}, .52, .31}, black = {{.012, .021, .023}, .21, .42},
    teal = {{.022, .19, .19}, .35, .26}, green = {{.087, .25, .225}, .63, .33},
    milk = {{.82, .65, .4}, .22, .4}, red = {{.79, .144, .019}, .28, .29},
    bulb = {{1, .57, .19}, 0, .22, 3}, white = {{1, .83, .55}, 0, .22, 2},
    wood = {{.86, .42, .157}, .11, .53, 0, 3};
Mat scale(Mat m, float f) {
    m.c *= f;
    return m;
}
Mat lit(float e) {
    return {{1, .44, .095}, .1, .25, e};
}
vector<V> vs;
vector<uint32_t> ids;
void vertex(P p, P n, Mat m) {
    vs.push_back({p, n, m.c, {m.metal, m.rough, m.glow, m.k}, {10, 10, 10, 10}});
}
void quad(P p, P b, P c, P d, Mat m) {
    P n = unit(crossp(b - p, d - p));
    uint32_t i = vs.size();
    for (P v : {p, b, c, d})
        vertex(v, n, m);
    float w = simd_length(b - p), h = simd_length(d - p);
    vs[i].dist = {0, 0, w, h};
    vs[i + 1].dist = {w, 0, 0, h};
    vs[i + 2].dist = {w, h, 0, 0};
    vs[i + 3].dist = {0, h, w, 0};
    ids.insert(ids.end(), {i, i + 1, i + 2, i, i + 2, i + 3});
}
void block(P p, P x, P y, P z, Mat m) {
    x *= .5;
    y *= .5;
    z *= .5;
    for (float i : {-1.f, 1.f}) {
        P k = p + x * i;
        quad(k - y - z, k + y - z, k + y + z, k - y + z, m);
        k = p + y * i;
        quad(k - x - z, k + x - z, k + x + z, k - x + z, m);
        k = p + z * i;
        quad(k - x - y, k + x - y, k + x + y, k - x + y, m);
    }
}
void box(P p, float x, float y, float z, Mat m) {
    block(p, X * x, Y * y, Z * z, m);
}
void beam(P p, P b, float w, float h, Mat m, P up = Z) {
    P u = unit(crossp(b - p, up));
    block((p + b) * .5, b - p, u * w, unit(crossp(u, b - p)) * h, m);
}
void tube(P p, P b, float r, Mat m, int N = 12, float r2 = -1, bool cap = true) {
    if (r2 < 0)
        r2 = r;
    P dir = unit(b - p), x = unit(crossp(dir, abs(dir.z) > .8 ? Y : Z)), y = crossp(dir, x);
    uint32_t i = vs.size();
    float rail = simd_length(b - p);
    for (int j = 0; j <= N; j++) {
        float t = tau * j / N, cs = cosf(t), sn = sinf(t);
        P u = x * cs + y * sn, n = unit(u + dir * ((r - r2) / rail));
        vertex(p + u * r, n, m);
        vs.back().dist = {r * cs, r * sn, 0, -1};
        vertex(b + u * r2, n, m);
        vs.back().dist = {r2 * cs, r2 * sn, rail, -1};
        if (j) {
            uint32_t k = i + j * 2;
            ids.insert(ids.end(), {k - 2, k - 1, k, k, k - 1, k + 1});
        }
    }
    if (cap)
        for (int f : {0, 1}) {
            uint32_t s = vs.size();
            for (int j = 0; j < N; j++) {
                vertex(vs[i + j * 2 + f].p, f ? dir : -dir, m);
                vs.back().dist = vs[i + j * 2 + f].dist;
                if (j > 1)
                    ids.insert(ids.end(), {s, s + j - 1, s + j});
            }
        }
}
void sphere(P p, float r, Mat m, int N = 18, P sc = {1, 1, 1}) {
    uint32_t i = vs.size();
    for (int j = 0; j <= N / 2; j++) {
        float t = PI * 2 * j / N;
        for (int k = 0; k <= N; k++) {
            P n = polar(tau * k / N) * sinf(t) + Z * cosf(t);
            P rest = r * n * sc;
            vertex(p + rest, unit(n / sc), m);
            vs.back().dist = {rest.x, rest.y, rest.z, -1};
            if (k && j) {
                uint32_t t = i + j * (N + 1) + k;
                ids.insert(ids.end(), {t, t - 1, t - N - 1, t - 1, t - N - 1, t - N - 2});
            }
        }
    }
}
void ring(P p, float r, float w, float h, Mat m, int N = 180, P x = X, P y = Y, float start = 0,
          float end = tau) {
    P z = crossp(x, y);
    for (int j = 0; j < N; j++) {
        float t = start + (end - start) * (j + .5) / N;
        P d = x * cosf(t) + y * sinf(t);
        block(p + d * r, d * w, crossp(z, d) * (r + w * .48) * (end - start) / N * 1.006f, z * h, m);
    }
}
void cam(P eye, P look, float f = 1.3, float focus = 0, float aperture = .023, float roll = 0) {
    roll *= .58f;
    a.eye = eye;
    a.f = unit(look - eye);
    P r = unit(crossp(a.f, Z)), u = crossp(r, a.f);
    a.r = (r * cosf(roll) + u * sinf(roll)) * f;
    a.u = (u * cosf(roll) - r * sinf(roll)) * f * 16 / 9;
    a.par.x = .019;
    a.par.y = focus ? focus : simd_length(look - eye);
    a.par.z = aperture;
}
void sun(P s, P center, float w) {
    a.sun = unit(s);
    a.center = center;
    a.par.w = w;
    a.sx = unit(crossp(Z, s)) / w;
    a.sy = crossp(a.sun, a.sx);
}
float displayGate;
float T;
int frame24;
float screenSeconds;
#include "scenes.h"
#include "stability.h"
#include "west.h"
#include "crossings.h"
#include "daylight.h"
#include "photography.h"
#include "lettering.h"
#include "output.h"
#include "pacificPass.h"
#include "ribbon.h"
id<MTLDevice> dev;
id<MTLTexture> tex(int w, int h, MTLPixelFormat fmt, bool mip = false, bool shared = false) {
    auto d = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt
                                                                width:w
                                                               height:h
                                                            mipmapped:mip];
    d.usage = MTLTextureUsageShaderRead | MTLTextureUsageRenderTarget |
              (shared ? MTLTextureUsageShaderWrite : 0);
    d.storageMode = shared ? MTLStorageModeShared : MTLStorageModePrivate;
    return [dev newTextureWithDescriptor:d];
}
void check(NSError *e) {
    if (e) {
        NSLog(@"%@", e);
        exit(1);
    }
}
// Drag the shutter slightly while a web of tile and rebar fills the lens.
float shutterWidth(int frame) {
    float center = (frame + .5f) / 24.f;
    // Keep the knuckles legible as the first deck boards turn into the lens.
    float pier = ramp(77.95, 78.54, center) * (1 - ramp(79.23, 79.81, center));
    float bay = ramp(74.11, 75.64, center) * (1 - ramp(77.37, 78.54, center));
    // A 108-degree shutter holds the hinge pins and hull in the fast approach.
    float dock = ramp(52.31, 53.38, center) * (1. - ramp(54.31, 55.58, center));
    float pickup = ramp(59.49, 60.21, center) * (1. - ramp(60.96, 61.66, center));
    float hill = ramp(11.62, 13.16, center) * (1 - ramp(17.7, 19.08, center));
    float macro = ramp(21.23, 22.1, center) * (1 - ramp(22.88, 23.79, center));
    float lattice = ramp(38.29, 39.65, center) * (1 - ramp(42.01, 43.72, center));
    float dive = ramp(35.65f, 36.46f, center) * (1 - ramp(37.11f, 37.98f, center));
    // Keep a moving inscription from sampling as separated shutter trails.
    float face = 1 - ramp(1.369f, 2.08f, center);
    float seat = ramp(2.08f, 2.125f, center) * (1 - ramp(3.66f, 4.f, center));
    return .464f - .159f * seat - .146f * face - .128f * dive - .154f * dock - .11f * pickup -
           .187f * bay - .186f * pier - .194f * hill - .161f * macro - .116f * lattice;
}
int main(int argc, char **argv) {
    @autoreleasepool {
        if (argc != 7)
            return 2;
        int w = atoi(argv[1]), h = w * 9 / 16, start = atoi(argv[2]), end = atoi(argv[3]);
        int N = atoi(argv[4]), advance = atoi(argv[5]);
        bool movie = string(argv[6]) == "movie";
        if (w < 320 || w > 3840 || w % 32 || start < 0 || start >= end || end > 2655 || N < 1 ||
            N > 64 || advance < -12 || advance > 12 || (advance && end > 96) ||
            (!movie && end != start + 1))
            return 2;
        int sh = w < 1400 ? 2048 : 4096;
        dev = MTLCreateSystemDefaultDevice();
        if (!dev) {
            fprintf(stderr, "No Metal device. Use a local Apple Silicon Mac.\n");
            return 6;
        }
        auto queue = [dev newCommandQueue];
        NSError *err = nil;
        NSString *src = [NSString stringWithContentsOfFile:@"src/optics.metal"
                                                  encoding:NSUTF8StringEncoding
                                                     error:&err];
        check(err);
        auto lib = [dev newLibraryWithSource:src options:nil error:&err];
        if (!lib)
            check(err);
        id<MTLRenderPipelineState> pipe[4];
        for (int i : {0, 1, 2, 3}) {
            auto d = [MTLRenderPipelineDescriptor new];
            d.vertexFunction = [lib newFunctionWithName:i == 1   ? @"vert"
                                                        : i == 2 ? @"incident"
                                                                 : @"shade"];
            if (i == 3) {
                d.vertexFunction = [lib newFunctionWithName:@"mirrorVert"];
                d.fragmentFunction = [lib newFunctionWithName:@"mirrorLight"];
                d.colorAttachments[0].pixelFormat = MTLPixelFormatRGBA16Float;
            }
            if (i == 2) {
                d.fragmentFunction = [lib newFunctionWithName:@"radiance"];
                d.colorAttachments[0].pixelFormat = MTLPixelFormatRGBA8Unorm;
            }
            if (i == 1) {
                d.fragmentFunction = [lib newFunctionWithName:@"frag"];
                d.colorAttachments[0].pixelFormat = MTLPixelFormatRGBA16Float;
            }
            d.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
            pipe[i] = [dev newRenderPipelineStateWithDescriptor:d error:&err];
            if (!pipe[i])
                check(err);
        }
        auto comp = [dev newComputePipelineStateWithFunction:[lib newFunctionWithName:@"finish"]
                                                       error:&err];
        if (!comp)
            check(err);
        auto depth = [MTLDepthStencilDescriptor new];
        depth.depthCompareFunction = MTLCompareFunctionLess;
        depth.depthWriteEnabled = YES;
        auto test = [dev newDepthStencilStateWithDescriptor:depth];
        vector<unsigned char> buf(size_t(w) * h * 4);
        auto color = tex(w, h, MTLPixelFormatRGBA16Float, true),
             out = tex(w, h, MTLPixelFormatRGBA8Unorm, false, true),
             z = tex(w, h, MTLPixelFormatDepth32Float), s = tex(sh, sh, MTLPixelFormatDepth32Float);
        auto mirror = tex(w / 2, h / 2, MTLPixelFormatRGBA16Float, true);
        auto waterDepth = tex(w / 2, h / 2, MTLPixelFormatDepth32Float);
        if (!mirror || !waterDepth)
            return 40;
        auto canopy = tex(sh, sh, MTLPixelFormatDepth32Float);
        auto flux = tex(sh, sh, MTLPixelFormatRGBA8Unorm);
        if (!canopy || !flux)
            return 33;
        // Use one pixel when the camera never sees the city relief.
        int side = end <= 96 ? 1 : relief::side;
        auto map = tex(side, side, MTLPixelFormatRGBA8Unorm, side > 1, true);
        auto lanes = tex(side, side, MTLPixelFormatRGBA8Unorm, side > 1, true);
        auto type =
            tex(end > 2400 ? 4096 : 1, end > 2400 ? 1024 : 1, MTLPixelFormatR8Unorm, false, true);
        auto accum = tex(w, h, MTLPixelFormatRGBA16Float, false, true);
        if (!color || !out || !z || !s || !map || !lanes || !type || !accum) {
            fprintf(stderr, "Cannot allocate render targets. Try a smaller width.\n");
            return 32;
        }
        {
            vector<relief::Pixel> land(side * side), traffic(side * side);
            if (side > 1)
                relief::engrave(land, traffic);
            [map replaceRegion:MTLRegionMake2D(0, 0, side, side)
                   mipmapLevel:0
                     withBytes:land.data()
                   bytesPerRow:side * 4];
            [lanes replaceRegion:MTLRegionMake2D(0, 0, side, side)
                     mipmapLevel:0
                       withBytes:traffic.data()
                     bytesPerRow:side * 4];
            if (side > 1) {
                auto init = [queue commandBuffer];
                auto mb = [init blitCommandEncoder];
                [mb generateMipmapsForTexture:map];
                [mb generateMipmapsForTexture:lanes];
                [mb endEncoding];
                [init commit];
                [init waitUntilCompleted];
                check(init.error);
            }
            if (end > 2400) {
                auto die = titleDie();
                [type replaceRegion:MTLRegionMake2D(0, 0, 4096, 1024)
                        mipmapLevel:0
                          withBytes:die.data()
                        bytesPerRow:4096];
            }
        }
        auto tick = chrono::steady_clock::now();
        for (int frame = start; frame < end; ++frame) {
            @autoreleasepool {
                int count = N;
                id<MTLCommandBuffer> pending = nil;
                for (int sample = 0; sample < count; sample++) {
                    @autoreleasepool {
                        vs.clear();
                        ids.clear();
                        a = {};
                        float shift = ((sample + .5f) / count - .5f);
                        float tickCenter = Ribbon::clock(frame + .5f);
                        float gate = Ribbon::clock(frame + .5f + shutterWidth(int(tickCenter)) * shift);
                        auto cut = Relay::sample(gate);
                        if (gate >= 328 && gate < 395) {
                            float u = (gate - 328) / 67;
                            cut.pose = 365.f + 55.6f * (u + .17f * u * (1 - u));
                        }
                        if (gate >= 395 && gate < 450)
                            cut.pose = 429.f + (gate - 395) * (52.8f / 55);
                        float when = cut.pose / 24.f;
                        if (frame < 51)
                            when += .187f * (1 - ramp(0, 1.345f, when));
                        if (gate >= 1290 && gate < 1368)
                            when = (1260.f + (cut.pose - 1290.f) * 108.f / 78.f) / 24.f;
                        int sourceIndex = int(cut.pose);

                        // The projector and the lens share the transport. Carry speed across
                        // open water, ease over the pilings, and clear the deck before the wheel.
                        when += .28f * ramp(70.72, 72.25, when) - .234f * ramp(72.25, 74.16, when) +
                                .344f * ramp(74.16, 77.43, when) - .589f * ramp(77.43, 79.51, when) +
                                .199f * ramp(79.51, 81.27, when);
                        // Keep pier, surf and bluff in one rise. Borrow the earlier stillness
                        // at the wheel to remove speed from the turn over the first houses.
                        when += .18f * ramp(85.48, 88.27, when) - .373f * ramp(89.19, 93.34, when) +
                                .193f * ramp(93.34, 96.61, when);
                        // Take half a second out of the settled lettering. Stay with the door
                        // after the light strikes it, before the letter O takes over from the lamp.
                        // The two clocks move together, including type, focus, sky and shutter.
                        when -=
                            .5f * ramp(101.19f, 102.48f, when) * (1.f - ramp(105.24f, 108.79f, when));
                        screenSeconds = when;
                        exposureTime = modelClock(when);
                        // Compose in bars. Let the camera arrive with the mechanics still in motion.
                        if (sourceIndex >= 334 && sourceIndex < 390) {
                            float v = (when * 24 - 334) / 56;
                            exposureTime =
                                modelClock(when + 31 * (1 - v) * (1 - v) * (1 + .68f * v) / 24);
                        }
                        if (sourceIndex >= 595 && sourceIndex < 695)
                            exposureTime = 24.83f + (when * 24 - 595) * .0288f;
                        if (sourceIndex >= 695 && sourceIndex < 788)
                            exposureTime = 27.71f + (when * 24 - 695) * .017f;
                        if (sourceIndex >= 788 && sourceIndex < 879)
                            exposureTime = 29.291f + (when * 24 - 788) * .0218f;
                        if (sourceIndex >= 879 && sourceIndex < 956) {
                            float v = (when * 24 - 879) / 77;
                            exposureTime =
                                modelClock(when + 26 * (1 - v) * (1 - v) * (1 + .674f * v) / 24);
                        }
                        if (sourceIndex >= 1078 && sourceIndex < 1199) {
                            float v = (when * 24 - 1078) / 121;
                            exposureTime = modelClock(when - v * v * (2 - v) * 1.63f);
                        }
                        if (sourceIndex >= 1199 && sourceIndex < 1260) {
                            // The source rail covers 58 frames in the last 51 display frames.
                            // Match the light clock to both adjacent shots, including its slope.
                            float u = sat((when * 24 - 1201) / 58.f);
                            float t0 = 3.14f * 51 / 81, t1 = 2.4f * 51 / 108;
                            exposureTime =
                                49.57f + 2.38f * ease(u) + u * (1 - u) * (t0 * (1 - u) - u * t1);
                        }
                        if (sourceIndex >= 1260 && sourceIndex < 1368)
                            exposureTime = 51.95f + (when * 24 - 1260) * (2.4f / 108);
                        if (sourceIndex >= 1368 && sourceIndex < 1592)
                            exposureTime = modelClock(when + .95f * (1 - ramp(57, 65.5, when)));
                        if (cut.south)
                            exposureTime = cut.south == 1 ? 32.05f + 2.116f * cut.progress
                                                          : 46.43f + 3.14f * cut.progress;

                        displayGate = gate;
                        bool wall = frame >= 815 && frame < 922;
                        if (wall && gate < 904) {
                            float phase = (gate - 815) / 89;
                            float end = 898.f / 24, v = (898.f - 879) / 77;
                            float stop = modelClock(end + 26 * (1 - v) * (1 - v) * (1 + .674f * v) / 24);
                            exposureTime = 32.05f + (stop - 32.05f) * phase;
                        }
                        bool flying = gate >= 1199 && gate < 1290;
                        bool channelView = gate >= 1209 && gate < 1290;
                        if (channelView)
                            exposureTime = 49.57f + 2.38f * (gate - 1209) / 81.f;
                        // In the opening, slide the action against a fixed lens and daylight clock.
                        T = setTime(max(0.f, exposureTime + advance / 24.f));
                        a.misc = {T, 1, 100, 0};
                        a.light = {0, .43, .34, .28};
                        a.atmo = {2.8, .67, .032, 1};
                        frame24 = sourceFrame(int(exposureTime * 24));
                        float layer = (channelView || cut.south) ? 0 : studioWeight(T);
                        if (flying && !channelView)
                            layer = ramp(1199, 1209, gate);
                        if (wall)
                            layer = (gate >= 899 ? 0 : ramp(885, 899, gate));
                        int passes = layer > 0.f ? 2 : 1;
                        Cam world = {};
                        const Cam initialized = a;
                        for (int pass = 0; pass < passes; pass++) {
                            if (wall) {
                                vs.clear();
                                ids.clear();
                                a = {};
                                a.misc = {T, 1, 100, 0};
                                Relay::enter(gate, T, pass);
                            } else if (flying) {
                                a = initialized;
                                vs.clear();
                                ids.clear();
                                if (channelView || pass == 1) {
                                    crossingChannel(gate, world);
                                    a.points.z = gate / 24.f;
                                } else {
                                    Relay::crossing(cut, T);
                                    world = a;
                                }
                            } else if (cut.south) {
                                Relay::crossing(cut, T);
                            } else if (pass == 0) {
                                scene(T);
                                take(when);
                                sunprintLens(gate);
                                Ribbon::descent(gate);
                                Ribbon::rodia(gate);
                                PacificPass::lens(gate);
                                world = a;
                            } else {
                                vs.clear();
                                ids.clear();
                                studioView(T, world);
                            }
                            // Focus pulls were measured on a depth pass of the animated model.
                            // Each stop follows the facing surface, independent of the rail target.
                            // No change of projection, timing or focus on the southbound arrival.
                            float offset = 0.f;
                            if (gate < 51)
                                offset = .013f * (1 - ramp(1, 18, gate));
                            if (gate >= 51 && gate < 96) {
                                // Follow the wheel on its near cheek, catch the rising hinge and
                                // give the upper tier the plane of focus as the gallery comes level.
                                offset = .004f + .037f * ramp(54, 61, gate) -
                                         .164f * ramp(61, 74, gate) + .184f * ramp(81, 96, gate);
                                a.par.z *=
                                    .767f - .204f * ramp(55, 76, gate) + .137f * ramp(80, 95, gate);
                            }
                            if (gate >= 328 && gate < 395)
                                offset = -.068f * ramp(328, 367, gate);
                            if (gate >= 395 && gate < 450)
                                offset =
                                    .047f - .146f * ramp(403, 422, gate) + .084f * ramp(430, 446, gate);
                            if (gate >= 450 && gate < 549)
                                offset = -.061f;
                            if (gate >= 549 && gate < 647)
                                offset = .088f - .045f * ramp(579, 604, gate);
                            if (gate >= 647 && gate < 741)
                                offset = -.046f - .079f * ramp(681, 709, gate);
                            if (gate >= 1368 && gate < 1592)
                                offset = -.109f * ramp(1436, 1506, gate);
                            if (gate >= 1592 && gate < 1671)
                                offset = -.19f * (1 - ramp(1612, 1666, gate));
                            if (gate >= 1872 && gate < 1995)
                                offset = -.152f * ramp(1872, 1909, gate) * (1 - ramp(1926, 1989, gate));
                            if (gate >= 2334 && gate < 2478)
                                offset = -.068f * ramp(2334, 2375, gate) +
                                         .178f * ramp(2385, 2422, gate) - .11f * ramp(2431, 2478, gate);
                            a.par.y /= 1 - offset;
                            // The front door gives up focus to the lamp just before switch-on.
                            if (gate > 2412.f && gate < 2478.f) {
                                float follow = ramp(2412, 2428, gate) * (1.f - ramp(2441, 2478, gate));
                                float distance = simd_dot(a.f, a.lamp - a.eye);
                                if (distance > a.par.x)
                                    a.par.y = lerp1(a.par.y, distance, follow);
                            }
                            if (!cut.south)
                                a.points.z = gate / 24.f;
                            // After the port, leave the light with the physical fixtures.
                            lightLosAngeles(exposureTime);
                            // Stratify subpixel positions independently of shutter time.
                            float dx = (fmodf((sample + .5f) *
                                                  (count == 23   ? 5
                                                   : count == 11 ? 3
                                                   : count == 7  ? 5
                                                                 : 1) /
                                                  count,
                                              1.f) -
                                        .5f);
                            a.r += a.f * (dx * 2 / w);
                            a.u += a.f * ((fmodf((sample + .5f) *
                                                     (count == 1    ? 1
                                                      : count == 4  ? 3
                                                      : count == 8  ? 5
                                                      : count == 23 ? 9
                                                      : count == 7  ? 3
                                                      : count == 11 ? 4
                                                                    : 2) /
                                                     count,
                                                 1.f) -
                                           .5f) *
                                          2 / h);
                            // Conserve exposure even for a dissolve ending during a shutter.
                            // Only the last pass of the last time sample resolves this frame.
                            a.points.w = (sample + .5f) / count;
                            bool resolve = sample == count - 1 && pass == passes - 1;
                            Q ext = {float(sample * 2 + pass), resolve ? -float(count) : float(count),
                                     pass == 0 ? 1 - layer : layer,
                                     modelClock(floorf(tickCenter) / 24.f)};
                            auto vb = [dev newBufferWithBytes:vs.data()
                                                       length:vs.size() * sizeof(V)
                                                      options:MTLResourceStorageModeShared];
                            auto ib = [dev newBufferWithBytes:ids.data()
                                                       length:ids.size() * 4
                                                      options:MTLResourceStorageModeShared];
                            auto cmd = [queue commandBuffer];
                            if (!vb || !ib || !cmd) {
                                fprintf(stderr, "Cannot allocate geometry for frame %d.\n", frame);
                                return 39;
                            }
                            // Use the same shutter pose for sky obstruction as for the sun.
                            Q skyField = {0, 0, 0, 0};
                            float clock = a.day.w;
                            if (a.misc.w == 4 && clock > 11 && clock < 34)
                                skyField = {13.57, -5.45, .31, 2.45};
                            else if (clock < 7 && a.misc.w == 0)
                                skyField = {0, 18.764, 0, 32};
                            else if (clock > 34 && clock < 46 && a.misc.w == 0)
                                skyField = {0, -1, 2.5, 7.96};
                            else if (clock > 51 && clock < 67 && a.misc.w != 4)
                                skyField = {0, -1, 0, 10};
                            else if (a.misc.w == 3)
                                skyField = {0, 0, 0, 14};
                            else if (clock > 87 && a.misc.w == 4) {
                                P c = village::inlay(village::focus);
                                skyField = {c.x, c.y, c.z, .255};
                            }
                            // The reflected view contains the moving geometry of this exact
                            // exposure. Keep its independent depth buffer out of the shadow atlas.
                            if (channelView || (flying && pass == 1)) {
                                auto pass = [MTLRenderPassDescriptor renderPassDescriptor];
                                auto dc = pass.depthAttachment;
                                dc.texture = waterDepth;
                                dc.loadAction = MTLLoadActionClear;
                                dc.storeAction = MTLStoreActionDontCare;
                                dc.clearDepth = 1;
                                auto cc = pass.colorAttachments[0];
                                cc.texture = mirror;
                                cc.loadAction = MTLLoadActionClear;
                                cc.storeAction = MTLStoreActionStore;
                                cc.clearColor = MTLClearColorMake(0, 0, 0, 0);
                                auto enc = [cmd renderCommandEncoderWithDescriptor:pass];
                                [enc setRenderPipelineState:pipe[3]];
                                [enc setDepthStencilState:test];
                                [enc setVertexBuffer:vb offset:0 atIndex:0];
                                [enc setVertexBytes:&a length:sizeof(a) atIndex:1];
                                [enc drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                                                indexCount:ids.size()
                                                 indexType:MTLIndexTypeUInt32
                                               indexBuffer:ib
                                         indexBufferOffset:0];
                                [enc endEncoding];
                                auto filter = [cmd blitCommandEncoder];
                                [filter generateMipmapsForTexture:mirror];
                                [filter endEncoding];
                            }
                            bool basin = skyField.w > 0;
                            for (int passID = basin ? -1 : 0; passID <= 1; passID++) {
                                int i = max(0, passID);
                                Cam light = a;
                                if (passID < 0) {
                                    light.center = {skyField.x, skyField.y, skyField.z};
                                    light.sun = Z;
                                    light.par.w = skyField.w;
                                    light.sx = X / light.par.w;
                                    light.sy = Y / light.par.w;
                                }
                                auto d = [MTLRenderPassDescriptor renderPassDescriptor];
                                auto da = d.depthAttachment;
                                da.texture = passID < 0 ? canopy : (i ? z : s);
                                da.loadAction = MTLLoadActionClear;
                                da.storeAction = MTLStoreActionStore;
                                da.clearDepth = 1;
                                if (i) {
                                    auto ca = d.colorAttachments[0];
                                    ca.texture = color;
                                    ca.loadAction = MTLLoadActionClear;
                                    ca.storeAction = MTLStoreActionStore;
                                    ca.clearColor =
                                        MTLClearColorMake(a.light.y, a.light.z, a.light.w, 150);
                                }
                                if (passID == 0) {
                                    auto ca = d.colorAttachments[0];
                                    ca.texture = flux;
                                    ca.loadAction = MTLLoadActionClear;
                                    ca.storeAction = MTLStoreActionStore;
                                    ca.clearColor = MTLClearColorMake(0, 0, 0, 0);
                                }
                                auto en = [cmd renderCommandEncoderWithDescriptor:d];
                                [en setRenderPipelineState:pipe[passID == 0 ? 2 : i]];
                                [en setDepthStencilState:test];
                                [en setVertexBuffer:vb offset:0 atIndex:0];
                                [en setVertexBytes:&light length:sizeof(light) atIndex:1];
                                if (i) {
                                    [en setFragmentTexture:mirror atIndex:5];
                                    [en setFragmentTexture:flux atIndex:4];
                                    [en setFragmentBytes:&skyField length:sizeof(skyField) atIndex:2];
                                    [en setFragmentBytes:&a length:sizeof(a) atIndex:1];
                                    [en setFragmentTexture:s atIndex:0];
                                    [en setFragmentTexture:map atIndex:1];
                                    [en setFragmentTexture:lanes atIndex:2];
                                    [en setFragmentTexture:basin ? canopy : s atIndex:3];
                                }
                                [en drawIndexedPrimitives:MTLPrimitiveTypeTriangle
                                               indexCount:ids.size()
                                                indexType:MTLIndexTypeUInt32
                                              indexBuffer:ib
                                        indexBufferOffset:0];
                                [en endEncoding];
                            }
                            auto bl = [cmd blitCommandEncoder];
                            [bl generateMipmapsForTexture:color];
                            [bl endEncoding];
                            auto e = [cmd computeCommandEncoder];
                            [e setComputePipelineState:comp];
                            [e setTexture:color atIndex:0];
                            [e setTexture:out atIndex:1];
                            [e setTexture:type atIndex:2];
                            [e setTexture:accum atIndex:3];
                            [e setBytes:&ext length:sizeof(ext) atIndex:1];
                            [e setBytes:&a length:sizeof(a) atIndex:0];
                            [e dispatchThreads:MTLSizeMake(w, h, 1)
                                threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
                            [e endEncoding];
                            // Encode the next pose during the preceding Metal pass. A single queue
                            // orders the shared accumulation texture. Retain at most two buffers.
                            [cmd commit];
                            if (pending) {
                                [pending waitUntilCompleted];
                                check(pending.error);
                            }
                            pending = cmd;
                            if (resolve) {
                                [cmd waitUntilCompleted];
                                check(cmd.error);
                                pending = nil;
                            }
                        }
                    }
                }
                [out getBytes:buf.data()
                    bytesPerRow:w * 4
                     fromRegion:MTLRegionMake2D(0, 0, w, h)
                    mipmapLevel:0];
                if (movie) {
                    if (fwrite(buf.data(), 1, buf.size(), stdout) != buf.size())
                        return 4;
                } else if (!writePNG(w, h, buf))
                    return 4;
                if ((frame - start) % 24 == 0 || frame + 1 == end)
                    fprintf(stderr, "Frame %d · %zu triangles · %.2f s\n", frame, ids.size() / 3,
                            chrono::duration<double>(chrono::steady_clock::now() - tick).count());
            }
        }
    }
}
