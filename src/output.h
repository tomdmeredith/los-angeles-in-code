// ImageIO writes PNG without a third-party encoder or a window server.
bool writePNG(int width, int height, const vector<unsigned char> &pixels) {
    auto data = [NSMutableData data];
    auto destination = CGImageDestinationCreateWithData((__bridge CFMutableDataRef)data,
                                                        CFSTR("public.png"), 1, nullptr);
    auto provider = CGDataProviderCreateWithData(nullptr, pixels.data(), pixels.size(), nullptr);
    auto space = CGColorSpaceCreateWithName(kCGColorSpaceSRGB);
    auto frame = CGImageCreate(width, height, 8, 32, 4 * width, space, kCGImageAlphaNoneSkipLast,
                               provider, nullptr, false, kCGRenderingIntentDefault);
    bool ok = false;
    if (destination && frame) {
        CGImageDestinationAddImage(destination, frame, nullptr);
        ok = CGImageDestinationFinalize(destination) &&
             fwrite(data.bytes, 1, data.length, stdout) == data.length;
    }
    if (frame)
        CGImageRelease(frame);
    if (space)
        CGColorSpaceRelease(space);
    if (provider)
        CGDataProviderRelease(provider);
    if (destination)
        CFRelease(destination);
    return ok;
}
