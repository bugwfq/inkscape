// SPDX-License-Identifier: GPL-2.0-or-later

#include "renderer/drawing/drawing.h"
#include "renderer/drawing/drawing-item.h"
#include "renderer/drawing/drawing-shape.h"
#include "renderer/drawing/drawing-group.h"
#include "renderer/drawing/drawing-image.h"
#include "renderer/pixel-output/jpeg.h"

#include "drawing-testbase.h"
#include "drawing-style-testbase.h"
#include "surface-testbase.h"

using namespace Inkscape::Renderer;

class DrawingTest : public ::testing::Test
{
public:
    void SetUp() override
    {
        size = {210, 210};
        bounds = {0, 0, 210, 210};
        scale = {1, 1};
        cmyk = Colors::Manager::get().find(Colors::Space::Type::CMYK);
        rgb = Colors::Manager::get().find(Colors::Space::Type::RGB);

        surface = std::make_shared<Surface>(size, 1, cmyk);
        context = std::make_unique<Context>(surface, bounds, scale);
    }

    Geom::IntPoint size = {210, 210};
    Geom::IntRect bounds;
    Geom::Scale scale;
    std::shared_ptr<Colors::Space::AnySpace> cmyk;
    std::shared_ptr<Colors::Space::AnySpace> rgb;
    std::shared_ptr<Surface> surface;
    std::unique_ptr<Context> context;
};

TEST_F(DrawingTest, TreeOfObjects)
{
    auto draw = Drawing();
    auto item = new DrawingShape(draw);
    auto image = new DrawingImage(draw);
    auto group = new DrawingGroup(draw);
    draw.setRoot(group);
    group->appendChild(item);
    group->appendChild(image);

    draw.render(*context, bounds, 0);
}

TEST_F(DrawingTest, Rectangle)
{
    auto drawing0 = Drawing();
    auto item2 = new DrawingShape(drawing0);
    { // "MO"
        auto pv = std::make_shared<Geom::PathVector>();
        {
            auto path = Geom::Path();
            path.append(Geom::QuadraticBezier(Geom::Point(19.1665, 136.699), Geom::Point(26.1665, 135.962), Geom::Point(30.342, 133.384)));
            path.append(Geom::LineSegment(Geom::Point(30.342, 133.384), Geom::Point(30.342, 67.0672)));
            path.append(Geom::QuadraticBezier(Geom::Point(30.342, 67.0672), Geom::Point(25.7981, 64.611), Geom::Point(18.5524, 63.7514)));
            path.append(Geom::LineSegment(Geom::Point(18.5524, 63.7514), Geom::Point(19.0436, 59.3303)));
            path.append(Geom::LineSegment(Geom::Point(19.0436, 59.3303), Geom::Point(42.7456, 59.3303)));
            path.append(Geom::LineSegment(Geom::Point(42.7456, 59.3303), Geom::Point(70.2546, 126.138)));
            path.append(Geom::LineSegment(Geom::Point(70.2546, 126.138), Geom::Point(96.7811, 59.3303)));
            path.append(Geom::LineSegment(Geom::Point(96.7811, 59.3303), Geom::Point(120.237, 59.3303)));
            path.append(Geom::LineSegment(Geom::Point(120.237, 59.3303), Geom::Point(119.623, 63.7514)));
            path.append(Geom::QuadraticBezier(Geom::Point(119.623, 63.7514), Geom::Point(112.869, 64.4882), Geom::Point(108.325, 67.0672)));
            path.append(Geom::LineSegment(Geom::Point(108.325, 67.0672), Geom::Point(108.325, 133.384)));
            path.append(Geom::QuadraticBezier(Geom::Point(108.325, 133.384), Geom::Point(112.378, 135.717), Geom::Point(120.237, 136.699)));
            path.append(Geom::LineSegment(Geom::Point(120.237, 136.699), Geom::Point(119.746, 141.243)));
            path.append(Geom::LineSegment(Geom::Point(119.746, 141.243), Geom::Point(85.6056, 141.243)));
            path.append(Geom::LineSegment(Geom::Point(85.6056, 141.243), Geom::Point(86.2196, 136.699)));
            path.append(Geom::QuadraticBezier(Geom::Point(86.2196, 136.699), Geom::Point(89.7811, 136.331), Geom::Point(92.36, 135.594)));
            path.append(Geom::QuadraticBezier(Geom::Point(92.36, 135.594), Geom::Point(95.0618, 134.857), Geom::Point(97.518, 133.384)));
            path.append(Geom::LineSegment(Geom::Point(97.518, 133.384), Geom::Point(97.518, 76.2778)));
            path.append(Geom::LineSegment(Geom::Point(97.518, 76.2778), Geom::Point(97.0267, 76.2778)));
            path.append(Geom::LineSegment(Geom::Point(97.0267, 76.2778), Geom::Point(72.0967, 141.243)));
            path.append(Geom::LineSegment(Geom::Point(72.0967, 141.243), Geom::Point(64.851, 141.243)));
            path.append(Geom::LineSegment(Geom::Point(64.851, 141.243), Geom::Point(38.6929, 75.1725)));
            path.append(Geom::LineSegment(Geom::Point(38.6929, 75.1725), Geom::Point(38.2017, 75.1725)));
            path.append(Geom::LineSegment(Geom::Point(38.2017, 75.1725), Geom::Point(38.2017, 133.384)));
            path.append(Geom::QuadraticBezier(Geom::Point(38.2017, 133.384), Geom::Point(42.5, 135.962), Geom::Point(50.1141, 136.699)));
            path.append(Geom::LineSegment(Geom::Point(50.1141, 136.699), Geom::Point(49.6228, 141.243)));
            path.append(Geom::LineSegment(Geom::Point(49.6228, 141.243), Geom::Point(18.5524, 141.243)));
            path.append(Geom::LineSegment(Geom::Point(18.5524, 141.243), Geom::Point(19.1665, 136.699)));
            pv->push_back(path);
        }
        {
            auto path = Geom::Path();
            path.append(Geom::QuadraticBezier(Geom::Point(160.764, 142.103), Geom::Point(142.711, 142.103), Geom::Point(134.852, 131.296)));
            path.append(Geom::QuadraticBezier(Geom::Point(134.852, 131.296), Geom::Point(127.115, 120.489), Geom::Point(127.115, 100.225)));
            path.append(Geom::QuadraticBezier(Geom::Point(127.115, 100.225), Geom::Point(127.115, 79.8392), Geom::Point(134.852, 69.0321)));
            path.append(Geom::QuadraticBezier(Geom::Point(134.852, 69.0321), Geom::Point(142.711, 58.225), Geom::Point(160.764, 58.225)));
            path.append(Geom::QuadraticBezier(Geom::Point(160.764, 58.225), Geom::Point(178.694, 58.225), Geom::Point(186.431, 69.1549)));
            path.append(Geom::QuadraticBezier(Geom::Point(186.431, 69.1549), Geom::Point(194.291, 79.962), Geom::Point(194.291, 100.348)));
            path.append(Geom::QuadraticBezier(Geom::Point(194.291, 100.348), Geom::Point(194.291, 120.611), Geom::Point(186.431, 131.419)));
            path.append(Geom::QuadraticBezier(Geom::Point(186.431, 131.419), Geom::Point(178.694, 142.103), Geom::Point(160.764, 142.103)));
            pv->push_back(path);
        }
        {
            auto path = Geom::Path();
            path.append(Geom::QuadraticBezier(Geom::Point(160.764, 136.085), Geom::Point(169.484, 136.085), Geom::Point(174.027, 131.419)));
            path.append(Geom::QuadraticBezier(Geom::Point(174.027, 131.419), Geom::Point(178.694, 126.629), Geom::Point(180.291, 118.892)));
            path.append(Geom::QuadraticBezier(Geom::Point(180.291, 118.892), Geom::Point(181.887, 111.155), Geom::Point(181.887, 100.348)));
            path.append(Geom::QuadraticBezier(Geom::Point(181.887, 100.348), Geom::Point(181.887, 89.4183), Geom::Point(180.291, 81.6814)));
            path.append(Geom::QuadraticBezier(Geom::Point(180.291, 81.6814), Geom::Point(178.694, 73.9444), Geom::Point(174.027, 69.1549)));
            path.append(Geom::QuadraticBezier(Geom::Point(174.027, 69.1549), Geom::Point(169.484, 64.3654), Geom::Point(160.764, 64.3654)));
            path.append(Geom::QuadraticBezier(Geom::Point(160.764, 64.3654), Geom::Point(152.045, 64.3654), Geom::Point(147.378, 69.1549)));
            path.append(Geom::QuadraticBezier(Geom::Point(147.378, 69.1549), Geom::Point(142.711, 73.9444), Geom::Point(141.115, 81.6814)));
            path.append(Geom::QuadraticBezier(Geom::Point(141.115, 81.6814), Geom::Point(139.518, 89.2954), Geom::Point(139.518, 100.225)));
            path.append(Geom::QuadraticBezier(Geom::Point(139.518, 100.225), Geom::Point(139.518, 117.05), Geom::Point(143.817, 126.629)));
            path.append(Geom::QuadraticBezier(Geom::Point(143.817, 126.629), Geom::Point(148.238, 136.085), Geom::Point(160.764, 136.085)));
            pv->push_back(path);
        }
        item2->setPath(pv);
    }
    StyleMockSource style0 = {
        .fill = {
            .set = true,
            .is_color = true,
            .color = Colors::Color(Colors::Manager::get().find("RGB"), {0.8, 0, 0}),
        },
        .stroke = {
           .set = true,
           .is_color = true,
           .color = Colors::Color(Colors::Manager::get().find("RGB"), {0.8, 0, 0}),
        },
        .paint_order = {
            .layer = {SP_CSS_PAINT_ORDER_FILL, SP_CSS_PAINT_ORDER_STROKE, SP_CSS_PAINT_ORDER_MARKER},
        },
        .stroke_width = 0,
        .stroke_linejoin = SP_STROKE_LINEJOIN_ROUND,
        .stroke_linecap = SP_STROKE_LINECAP_ROUND,
    };
    item2->setStyle(&style0, (StyleMockSource *)(nullptr));
    drawing0.setRoot(item2);

    auto uc = UpdateContext{};
    item2->update(Geom::IntRect(0, 210, 0, 210), uc, 31, 31);

    drawing0.render(*context, bounds, 0);
    surface->write_to_png("/tmp/tst");
    surface->run_pixel_filter(PixelFilter::JpegOutput("/tmp/tst.jpeg", 75));
    /*
    EXPECT_IMAGE_IS(*surface,
                    "       "
                    " fffff "
                    " fffff "
                    " fffff "
                    " fffff "
                    " fffff "
                    "       ");
                    */
}

/*
  Local Variables:
  mode:c++
  c-file-style:"stroustrup"
  c-file-offsets:((innamespace . 0)(inline-open . 0)(case-label . +))
  indent-tabs-mode:nil
  fill-column:99
  End:
*/
// vim: filetype=cpp:expandtab:shiftwidth=4:tabstop=8:softtabstop=4:fileencoding=utf-8:textwidth=99 :
