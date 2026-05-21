// SPDX-License-Identifier: GPL-2.0-or-later

#include "renderer/drawing/drawing-paintserver.h"

#include "drawing-testbase.h"
#include "surface-testbase.h"

using namespace Inkscape::Renderer;

struct PaintServerMockSource
{
    PaintServerType type = PaintServerType::INVALID;
    SPGradientSpread spread;
    SPGradientUnits units;
    Geom::Affine transform;

    std::optional<Colors::Color> color;
    std::optional<SPGradientVector> vector;
    std::optional<SPGradientMesh> mesh;
    
    bool isValid() const { return is_valid; }

    PaintServerType getPaintType() const { return type; }
 
    Colors::Color    const  getSolidColor() const { return color ? *color : Colors::Color(0x0); }
    SPGradientMesh   const *getGradientMesh() const { return mesh ? &*mesh : nullptr; }
    SPGradientVector const *getGradientVector() const { return vector ? &*vector : nullptr; }
    SPGradientSpread getSpread() const { return spread; }
    SPGradientUnits  getUnits() const { return units; }
    Geom::Affine     getGradientTransform() const { return transform; } 

    bool is_valid = true;
};

struct StyleMockSource
{
    struct Double
    {
        double value = 0.0;
        double as_double() const { return value; }
    };
    template <typename T>
    struct Enum
    {
        T value;
        T as_enum() const { return value; }
    };

    struct PaintMockSource
    {
        bool set;
        bool is_paintserver;
        bool is_color;
        bool is_none;
        std::optional<Colors::Color> color;
        SPPaintOrigin paintOrigin;
        SPPaintOrigin paintSource;

        bool isPaintserver() const { return href.get() && href->getObject(); }
        bool isColor() const { return is_color; }
        bool isNone() const { return is_none; }
        bool isValid() const { return true; }
        Colors::Color getColor() const { return *color; }

        struct Href
        {
            std::unique_ptr<PaintServerMockSource> server;
            PaintServerMockSource *getObject() const { return server.get(); }
        };
        std::unique_ptr<Href> href;
    };

    PaintMockSource fill;
    PaintMockSource stroke;
    PaintMockSource text_decoration_fill;
    PaintMockSource text_decoration_stroke;
    PaintMockSource text_decoration_color;

    struct PaintOrder { std::array<Enum<SPPaintOrderLayer>, 3> layer; };
    PaintOrder paint_order;

    Double opacity           = {1.0};
    Double fill_opacity      = {1.0};
    Double stroke_opacity    = {1.0};
    Double stroke_width      = {1.0};
    Double stroke_dashoffset = {0.0};
    double font_size;
    Double stroke_miterlimit;

    Enum<SPWindRule> fill_rule;
    Enum<SPWindRule> clip_rule;
    Enum<SPStrokeJoinType> stroke_linejoin;
    Enum<SPStrokeCapType> stroke_linecap;
    Enum<SPCSSDirection> direction;
    Enum<SPImageRendering> image_rendering;
    Enum<SPEnableBackground> enable_background;

    struct StrokeExtensions
    {
        bool hairline = false;
    };
    StrokeExtensions stroke_extensions;

    struct VectorEffect
    {
        double size;
        bool rotate;
        bool fixed;
        bool stroke;
    };
    VectorEffect vector_effect;

    struct StrokeArray
    {
        std::vector<double> values;
        bool is_valid() const { return true; }
    };
    StrokeArray stroke_dasharray;

    struct TextDecorationLine
    {
        bool inherit;
        bool underline;
        bool overline;
        bool line_through;
        bool blink;
    };
    TextDecorationLine text_decoration_line;

    struct TextDecorationStyle
    {
        bool inherit;
        bool solid;
        bool isdouble;
        bool dotted;
        bool dashed;
        bool wavy;
    };
    TextDecorationStyle text_decoration_style;

    struct TextDecorationData
    {
        double phase_length;
        double tspan_line_start;
        double tspan_line_end;
        double tspan_width;
        double ascender;
        double descender;
        double underline_thickness;
        double underline_position;
        double line_through_thickness;
        double line_through_position;
    };
    TextDecorationData text_decoration_data;

    struct TextDecoration { StyleMockSource *style_td = nullptr; };
    TextDecoration text_decoration;
};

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
