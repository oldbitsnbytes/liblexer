#include "playground.h"


#include <iostream>
#include <cmath>
#include <algorithm>
#include <iomanip>

struct RGB {
    unsigned char r, g, b;
};

struct Lab {
    double L, a, b;
};

// Conversion sRGB (0-255) vers CIELAB (illuminant D65)
Lab rgbToLab(RGB color) {
    auto pivotRgb = [](double n) {
        n /= 255.0;
        return (n > 0.04045) ? std::pow((n + 0.055) / 1.055, 2.4) : (n / 12.92);
    };

    double r = pivotRgb(color.r) * 100.0;
    double g = pivotRgb(color.g) * 100.0;
    double b = pivotRgb(color.b) * 100.0;

    // RGB vers XYZ (D65)
    double x = r * 0.4124564 + g * 0.3575761 + b * 0.1804375;
    double y = r * 0.2126729 + g * 0.7151522 + b * 0.0721750;
    double z = r * 0.0193339 + g * 0.1191920 + b * 0.9503041;

    // Normalisation blanc de référence D65
    x /= 95.047;
    y /= 100.000;
    z /= 108.883;

    auto pivotXyz = [](double n) {
        return (n > 0.008856) ? std::cbrt(n) : (7.787 * n + 16.0 / 116.0);
    };

    x = pivotXyz(x);
    y = pivotXyz(y);
    z = pivotXyz(z);

    return {
        (116.0 * y) - 16.0,
        500.0 * (x - y),
        200.0 * (y - z)
    };
}

// Distance perceptuelle CIEDE2000
double deltaE2000(RGB c1, RGB c2) {
    Lab lab1 = rgbToLab(c1);
    Lab lab2 = rgbToLab(c2);

    const double pi = 3.14159265358979323846;
    auto deg2rad = [pi](double deg) { return deg * (pi / 180.0); };
    auto rad2deg = [pi](double rad) { return rad * (180.0 / pi); };

    double C1 = std::hypot(lab1.a, lab1.b);
    double C2 = std::hypot(lab2.a, lab2.b);
    double C_bar = (C1 + C2) / 2.0;

    double C_bar7 = std::pow(C_bar, 7.0);
    double G = 0.5 * (1.0 - std::sqrt(C_bar7 / (C_bar7 + std::pow(25.0, 7.0))));

    double a1p = (1.0 + G) * lab1.a;
    double a2p = (1.0 + G) * lab2.a;

    double C1p = std::hypot(a1p, lab1.b);
    double C2p = std::hypot(a2p, lab2.b);

    auto calcHue = [rad2deg](double b, double ap) {
        if (b == 0.0 && ap == 0.0) return 0.0;
        double h = rad2deg(std::atan2(b, ap));
        return (h >= 0.0) ? h : h + 360.0;
    };

    double h1p = calcHue(lab1.b, a1p);
    double h2p = calcHue(lab2.b, a2p);

    double dLp = lab2.L - lab1.L;
    double dCp = C2p - C1p;

    double dhp = 0.0;
    if (C1p * C2p != 0.0) {
        double diff = h2p - h1p;
        if (std::abs(diff) <= 180.0) dhp = diff;
        else if (diff > 180.0) dhp = diff - 360.0;
        else dhp = diff + 360.0;
    }
    double dHp = 2.0 * std::sqrt(C1p * C2p) * std::sin(deg2rad(dhp / 2.0));

    double L_barp = (lab1.L + lab2.L) / 2.0;
    double C_barp = (C1p + C2p) / 2.0;

    double h_barp = h1p + h2p;
    if (C1p * C2p != 0.0) {
        if (std::abs(h1p - h2p) <= 180.0) h_barp /= 2.0;
        else if (h1p + h2p < 360.0) h_barp = (h1p + h2p + 360.0) / 2.0;
        else h_barp = (h1p + h2p - 360.0) / 2.0;
    }

    double T = 1.0 - 0.17 * std::cos(deg2rad(h_barp - 30.0))
                   + 0.24 * std::cos(deg2rad(2.0 * h_barp))
                   + 0.32 * std::cos(deg2rad(3.0 * h_barp + 6.0))
                   - 0.20 * std::cos(deg2rad(4.0 * h_barp - 63.0));

    double dTheta = 30.0 * std::exp(-std::pow((h_barp - 275.0) / 25.0, 2.0));
    double C_barp7 = std::pow(C_barp, 7.0);
    double RC = 2.0 * std::sqrt(C_barp7 / (C_barp7 + std::pow(25.0, 7.0)));

    double L_barp50_2 = std::pow(L_barp - 50.0, 2.0);
    double SL = 1.0 + (0.015 * L_barp50_2) / std::sqrt(20.0 + L_barp50_2);
    double SC = 1.0 + 0.045 * C_barp;
    double SH = 1.0 + 0.015 * C_barp * T;
    double RT = -std::sin(deg2rad(2.0 * dTheta)) * RC;

    return std::sqrt(
        std::pow(dLp / SL, 2.0) +
        std::pow(dCp / SC, 2.0) +
        std::pow(dHp / SH, 2.0) +
        RT * (dCp / SC) * (dHp / SH)
    );
}

double deltaE2000Strict(RGB c1, RGB c2, double kL = 1.0, double kC = 0.5, double kH = 0.5) {
    Lab lab1 = rgbToLab(c1);
    Lab lab2 = rgbToLab(c2);

    const double pi = 3.14159265358979323846;
    auto deg2rad = [pi](double deg) { return deg * (pi / 180.0); };
    auto rad2deg = [pi](double rad) { return rad * (180.0 / pi); };

    double C1 = std::hypot(lab1.a, lab1.b);
    double C2 = std::hypot(lab2.a, lab2.b);
    double C_bar = (C1 + C2) / 2.0;

    double C_bar7 = std::pow(C_bar, 7.0);
    double G = 0.5 * (1.0 - std::sqrt(C_bar7 / (C_bar7 + std::pow(25.0, 7.0))));

    double a1p = (1.0 + G) * lab1.a;
    double a2p = (1.0 + G) * lab2.a;

    double C1p = std::hypot(a1p, lab1.b);
    double C2p = std::hypot(a2p, lab2.b);

    auto calcHue = [rad2deg](double b, double ap) {
        if (b == 0.0 && ap == 0.0) return 0.0;
        double h = rad2deg(std::atan2(b, ap));
        return (h >= 0.0) ? h : h + 360.0;
    };

    double h1p = calcHue(lab1.b, a1p);
    double h2p = calcHue(lab2.b, a2p);

    double dLp = lab2.L - lab1.L;
    double dCp = C2p - C1p;

    double dhp = 0.0;
    if (C1p * C2p != 0.0) {
        double diff = h2p - h1p;
        if (std::abs(diff) <= 180.0) dhp = diff;
        else if (diff > 180.0) dhp = diff - 360.0;
        else dhp = diff + 360.0;
    }
    double dHp = 2.0 * std::sqrt(C1p * C2p) * std::sin(deg2rad(dhp / 2.0));

    double L_barp = (lab1.L + lab2.L) / 2.0;
    double C_barp = (C1p + C2p) / 2.0;

    double h_barp = h1p + h2p;
    if (C1p * C2p != 0.0) {
        if (std::abs(h1p - h2p) <= 180.0) h_barp /= 2.0;
        else if (h1p + h2p < 360.0) h_barp = (h1p + h2p + 360.0) / 2.0;
        else h_barp = (h1p + h2p - 360.0) / 2.0;
    }

    double T = 1.0 - 0.17 * std::cos(deg2rad(h_barp - 30.0))
                   + 0.24 * std::cos(deg2rad(2.0 * h_barp))
                   + 0.32 * std::cos(deg2rad(3.0 * h_barp + 6.0))
                   - 0.20 * std::cos(deg2rad(4.0 * h_barp - 63.0));

    double dTheta = 30.0 * std::exp(-std::pow((h_barp - 275.0) / 25.0, 2.0));
    double C_barp7 = std::pow(C_barp, 7.0);
    double RC = 2.0 * std::sqrt(C_barp7 / (C_barp7 + std::pow(25.0, 7.0)));

    double L_barp50_2 = std::pow(L_barp - 50.0, 2.0);
    double SL = 1.0 + (0.015 * L_barp50_2) / std::sqrt(20.0 + L_barp50_2);
    double SC = 1.0 + 0.045 * C_barp;
    double SH = 1.0 + 0.015 * C_barp * T;
    double RT = -std::sin(deg2rad(2.0 * dTheta)) * RC;

    double termL = dLp / (kL * SL);
    double termC = dCp / (kC * SC);
    double termH = dHp / (kH * SH);

    return std::sqrt(termL * termL + termC * termC + termH * termH + RT * termC * termH);
}

static int merge_css_xterm256_rgb() {

    
    std::vector<color::css_t> assigned_color_css{};
    struct assigned_css {
        color::css_t cs;
        int xterm256_index{-1};
    };

    std::vector<assigned_css> css_xterm256{};
    std::vector<color::table>& new_xterm256 = color::xterm256_data;

    for (auto & css : color::css_data) {
        int ix = 0;
        for (auto& term : color::xterm256_data) {
            auto delta = deltaE2000Strict({static_cast<u8>(css.R),static_cast<u8>(css.G),static_cast<u8>(css.B)}, {static_cast<u8>(term.R),static_cast<u8>(term.G),static_cast<u8>(term.B)});
            if (delta <= 6) {
                assigned_css col;
                // col.cs = css;
                // col.xterm256_index = ix++;
                term.color_name = css.Name;
                css.DeltaE = delta;
                break;
            }
        }
    }
    // (re-)generate colors_table.cxx
    auto _ = log::enter("Merging the CSS table into the XTerm256 colors:");
    for (auto & colr : color::xterm256_data) {
        //{.Index = color::Black,              .color_name = "Black"                , .R = 0x00, .G = 0x00, .B = 0x00},
        sl::string colname = "\"";
        colname << colr.color_name << "\"";
        std::string line = std::format("{{color::{:<20s}}},", colname);
        log::write << line << log::eol;
    }
    for (auto & colr : color::xterm256_data) {
        //{.Index = color::Black,              .color_name = "Black"                , .R = 0x00, .G = 0x00, .B = 0x00},
        sl::string colname = "\"";
        colname << colr.color_name << "\"";
        std::string line = std::format("{{.Index = color::{:<20s}, .color_name = {:<20s}, .R = 0x{:<04x}, .G = 0x{:<04x}, .B = 0x{:<04x}}},", colr.color_name,colname,colr.R,colr.G,colr.B);
        log::write << line << log::eol;

    }
    return new_xterm256.size();
}


rem::code playground::start_log_thread()
{
    m_log.open(std::ios_base::out|std::ios_base::trunc);
    log::info << rem::this_location() << log::eol;
    log::write << "Started logbook thread." << log::eol;
    return rem::Ready;
}

rem::code playground::end_log_thread()
{
    log::info << rem::this_location() << log::eol;
    m_log.stop(); // waits for  the book::file::run to gracefully terminates.
    return rem::Done;
}


rem::code playground::test_scan_number(std::string_view num_text)
{
    sl::lang::scanner scanner;
    scanner = num_text;
    auto _ = log::enter("Test scan numeric expression literal:");
    auto result = scanner.scan_num_expr();
    if (!result.first) {
        log::error << result.first << log::eol;
        auto id = scanner.scan_identifier();
        log::write << id.first << log::eol;
        if (!id.first) {
            log::write << id.first << log::eol;
            return id.first;
        }
        log::info << "scanned '" << id.second << "'"  << log::eol;
    }
    // number test is  valid:
    auto n = result.second;
    log::status <<  "scanned: [" << color::Yellow << n.value<float>() << color::R <<"]:" << sl::lang::component::type_name(n.value_type) << " -> "<< result.first  <<  ";" << log::eol;
   return rem::Ready;
}


rem::code playground::run()
{
    playground play;
    play.start_log_thread();
    auto _ = log::enter("Playground is set");
    log::message << "Starting log thread." << log::eol;
    //log::info << "check merge_css_xterm256(): " << merge_css_xterm256_rgb() << log::eol;
    log::info << "Create parent-child object:" << log::eol;
    auto* parent = new sl::object();
    auto* child = new sl::object(parent);
    std::cout << " Now testing scanner with 42.042" << std::endl;
    std::cerr << playground::test_scan_number("42.042") << std::endl;
    log::info << "Deleting parent object:" << log::eol;
    delete parent;
    play.end_log_thread();
    return rem::Success;
}


