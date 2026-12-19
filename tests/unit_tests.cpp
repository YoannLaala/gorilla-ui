#include "overlay.hpp"

#include <algorithm>

int main(int argc, char** argv)
{
    if (argc != 2 || std::string_view(argv[1]) != "draw-data")
        return 1;

    Gorilla::UI::Overlay overlay;
    overlay.begin_frame(640, 480, 1.0f / 60.0f, {100, 100, false, 0});
    if (overlay.begin_panel("Viewer"))
    {
        overlay.text("121 spheres");
        overlay.button("Reset camera");
    }
    overlay.end_panel();
    const auto frame = overlay.end_frame();
    const auto texture = overlay.texture();
    return !frame.vertices.empty() && !frame.indices.empty() && !frame.draws.empty() && !texture.rgba.empty()
        && *std::max_element(frame.indices.begin(), frame.indices.end()) < frame.vertices.size() ? 0 : 1;
}
