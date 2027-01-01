/*
 * pixel-font.cc
 * Copyright 2026 Audacious developers
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions, and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions, and the following disclaimer in the documentation
 *    provided with the distribution.
 *
 * This software is provided "as is" and without any warranty, express or
 * implied. In no event shall the authors be liable for any damages arising from
 * the use of this software.
 */

#include "pixel-font.h"

#include <string.h>
#include <glib.h>

struct Glyph {
    gunichar ch;
    const char * rows[PIXEL_FONT_HEIGHT];
};

static const Glyph glyphs[] = {
    {0x0393, {"####.", "#....", "#....", "#....", "#....", "#...."}}, /* Γ */
    {0x0394, {".##..", ".##..", "#..#.", "#..#.", "#..#.", "####."}}, /* Δ */
    {0x0398, {".##..", "#..#.", "####.", "####.", "#..#.", ".##.."}}, /* Θ */
    {0x039B, {".##..", ".##..", "#..#.", "#..#.", "#..#.", "#..#."}}, /* Λ */
    {0x039E, {"####.", ".....", ".##..", ".##..", ".....", "####."}}, /* Ξ */
    {0x03A0, {"####.", "#..#.", "#..#.", "#..#.", "#..#.", "#..#."}}, /* Π */
    {0x03A3, {"####.", "#....", ".#...", ".#...", "#....", "####."}}, /* Σ */
    {0x03A6, {"..#..", ".###.", "#.#.#", "#.#.#", ".###.", "..#.."}}, /* Φ */
    {0x03A8, {"#.#.#", "#.#.#", "#.#.#", ".###.", "..#..", "..#.."}}, /* Ψ */
    {0x03A9, {".##..", "#..#.", "#..#.", "#..#.", ".##..", "####."}}, /* Ω */
    {0x03AA, {".#.#.", ".....", ".###.", "..#..", "..#..", ".###."}}, /* Ϊ */
    {0x03AB, {"#..#.", ".....", "#..#.", ".###.", "...#.", ".##.."}}, /* Ϋ */

    {0x0411, {"####.", "#....", "###..", "#..#.", "#..#.", "###.."}}, /* Б */
    {0x0414, {".##..", "#.#..", "#.#..", "#.#..", "####.", "#..#."}}, /* Д */
    {0x0416, {"#.#.#", "#.#.#", ".###.", "#.#.#", "#.#.#", "#.#.#"}}, /* Ж */
    {0x0417, {"###..", "...#.", ".##..", "...#.", "...#.", "###.."}}, /* З */
    {0x0418, {"#..#.", "#..#.", "#.##.", "##.#.", "#..#.", "#..#."}}, /* И */
    {0x0419, {".##..", ".....", "#..#.", "#.##.", "##.#.", "#..#."}}, /* Й */
    {0x041B, {".###.", "#..#.", "#..#.", "#..#.", "#..#.", "#..#."}}, /* Л */
    {0x0424, {"..#..", ".###.", "#.#.#", "#.#.#", ".###.", "..#.."}}, /* Ф */
    {0x0426, {"#..#.", "#..#.", "#..#.", "#..#.", "####.", "...#."}}, /* Ц */
    {0x0427, {"#..#.", "#..#.", "#..#.", ".###.", "...#.", "...#."}}, /* Ч */
    {0x0428, {"#.#.#", "#.#.#", "#.#.#", "#.#.#", "#.#.#", "#####"}}, /* Ш */
    {0x0429, {"#.#.#", "#.#.#", "#.#.#", "#.#.#", "#####", "....#"}}, /* Щ */
    {0x042A, {"##...", ".#...", ".##..", ".#.#.", ".#.#.", ".##.."}}, /* Ъ */
    {0x042B, {"#...#", "#...#", "##..#", "#.#.#", "#.#.#", "##..#"}}, /* Ы */
    {0x042C, {"#....", "#....", "###..", "#..#.", "#..#.", "###.."}}, /* Ь */
    {0x042D, {"###..", "...#.", ".###.", "...#.", "...#.", "###.."}}, /* Э */
    {0x042E, {"#..#.", "#.#.#", "###.#", "#.#.#", "#.#.#", "#..#."}}, /* Ю */
    {0x042F, {".###.", "#..#.", "#..#.", ".###.", ".#.#.", "#..#."}}, /* Я */
    {0x0404, {".###.", "#....", "###..", "#....", "#....", ".###."}}, /* Є */
    {0x0490, {"...#.", "####.", "#....", "#....", "#....", "#...."}}, /* Ґ */
    {0x040E, {".##..", ".....", "#..#.", ".###.", "...#.", ".##.."}}, /* Ў */
    {0x0402, {"###..", ".#...", ".###.", ".#..#", ".#..#", ".#.#."}}, /* Ђ */
    {0x040B, {"##...", "####.", ".#...", ".##..", ".#.#.", ".#.#."}}, /* Ћ */
    {0x0409, {".##..", "#.#..", "#.##.", "#.#.#", "#.#.#", "#.##."}}, /* Љ */
    {0x040A, {"#.#..", "#.#..", "####.", "#.#.#", "#.#.#", "#.##."}}, /* Њ */
    {0x040F, {"#..#.", "#..#.", "#..#.", "#..#.", "####.", ".#..."}}, /* Џ */

    {0x00C4, {"#..#.", ".....", ".##..", "#..#.", "####.", "#..#."}}, /* Ä */
    {0x00CB, {"#..#.", ".....", "####.", "###..", "#....", "####."}}, /* Ë */
    {0x00CF, {".#.#.", ".....", ".###.", "..#..", "..#..", ".###."}}, /* Ï */
    {0x00D6, {"#..#.", ".##..", "#..#.", "#..#.", "#..#.", ".##.."}}, /* Ö */
    {0x00DC, {"#..#.", ".....", "#..#.", "#..#.", "#..#.", ".###."}}, /* Ü */
    {0x0178, {"#..#.", ".....", "#..#.", ".###.", "...#.", ".##.."}}, /* Ÿ */
    {0x00DF, {".##..", "#..#.", "#.#..", "#..#.", "#..#.", "#.#.."}}, /* ß */
    {0x00C5, {".##..", "#..#.", ".##..", "#..#.", "####.", "#..#."}}, /* Å */
    {0x00C6, {".###.", "#.#..", "####.", "#.#..", "#.#..", "#.##."}}, /* Æ */
    {0x0152, {".###.", "#.#..", "#.##.", "#.#..", "#.#..", ".###."}}, /* Œ */
    {0x00D8, {".###.", "#.##.", "#.##.", "##.#.", "##.#.", "###.."}}, /* Ø */
    {0x00D0, {".##..", ".#.#.", "##.#.", ".#.#.", ".#.#.", ".##.."}}, /* Ð */
    {0x00DE, {"#....", "###..", "#..#.", "#..#.", "###..", "#...."}}, /* Þ */
    {0x0141, {".#...", ".#.#.", ".##..", "##...", ".#...", ".###."}}, /* Ł */
    {0x00C7, {".##..", "#..#.", "#....", "#..#.", ".##..", ".#..."}}, /* Ç */
    {0x015E, {".###.", "#....", ".##..", "...#.", "###..", ".#..."}}, /* Ş */
    {0x0162, {".###.", "..#..", "..#..", "..#..", "..#..", ".##.."}}, /* Ţ */
    {0x0104, {".##..", "#..#.", "####.", "#..#.", "#..#.", "...#."}}, /* Ą */
    {0x0118, {"####.", "#....", "###..", "#....", "####.", "..#.."}}, /* Ę */

    {0x00A1, {".#...", ".....", ".#...", ".#...", ".#...", ".#..."}}, /* ¡ */
    {0x00BF, {".#...", ".....", ".#...", "#....", "#..#.", ".##.."}}, /* ¿ */
    {0x00AB, {".....", ".#.#.", "#.#..", ".#.#.", ".....", "....."}}, /* « */
    {0x00BB, {".....", "#.#..", ".#.#.", "#.#..", ".....", "....."}}, /* » */
    {0x00B0, {".##..", ".##..", ".....", ".....", ".....", "....."}}, /* ° */
    {0x00B7, {".....", ".....", ".##..", ".##..", ".....", "....."}}, /* · */
    {0x20AC, {".###.", "#....", "###..", "###..", "#....", ".###."}}, /* € */
    {0x00A3, {".##..", "#..#.", "#....", "###..", "#....", "####."}}, /* £ */
    {0x2665, {".....", ".#.#.", "#####", ".###.", "..#..", "....."}}, /* ♥ */
    {0x2605, {"..#..", "..#..", "#####", ".###.", ".#.#.", "....."}}, /* ★ */
    {0x266A, {"..#..", "..##.", "..#..", "..#..", "###..", "##..."}}, /* ♪ */
};

/* letters of reduced height, leaving the first row free for an accent */
struct ShortGlyph {
    char ch;
    const char * rows[PIXEL_FONT_HEIGHT - 1];
};

static const ShortGlyph short_glyphs[] = {
    {'A', {".##..", "#..#.", "####.", "#..#.", "#..#."}},
    {'C', {".##..", "#..#.", "#....", "#..#.", ".##.."}},
    {'D', {"###..", "#..#.", "#..#.", "#..#.", "###.."}},
    {'E', {"####.", "#....", "###..", "#....", "####."}},
    {'G', {".###.", "#....", "#.##.", "#..#.", ".##.."}},
    {'I', {".###.", "..#..", "..#..", "..#..", ".###."}},
    {'L', {"#....", "#....", "#....", "#....", "####."}},
    {'N', {"#..#.", "##.#.", "#.##.", "#..#.", "#..#."}},
    {'O', {".##..", "#..#.", "#..#.", "#..#.", ".##.."}},
    {'R', {"###..", "#..#.", "###..", "#..#.", "#..#."}},
    {'S', {".###.", "#....", ".##..", "...#.", "###.."}},
    {'T', {".###.", "..#..", "..#..", "..#..", "..#.."}},
    {'U', {"#..#.", "#..#.", "#..#.", "#..#.", ".###."}},
    {'W', {"#..#.", "#..#.", "####.", "####.", "#..#."}},
    {'Y', {"#..#.", "#..#.", ".###.", "...#.", ".##.."}},
    {'Z', {"####.", "..#..", ".#...", "#....", "####."}},
};

struct Accent {
    gunichar ch;
    const char * row;
};

static const Accent accents[] = {
    {0x0300, ".#..."}, /* grave */
    {0x0301, "..#.."}, /* acute */
    {0x0302, ".##.."}, /* circumflex */
    {0x0303, ".#.#."}, /* tilde */
    {0x0304, ".##.."}, /* macron */
    {0x0306, ".##.."}, /* breve */
    {0x0307, "..#.."}, /* dot above */
    {0x0308, "#..#."}, /* diaeresis */
    {0x030A, ".##.."}, /* ring above */
    {0x030B, ".#.#."}, /* double acute */
    {0x030C, ".##.."}  /* caron */
};

/* characters that look the same as one in the skin */
struct SkinAlias {
    gunichar ch;
    char ascii;
};

static const SkinAlias skin_aliases[] = {
    /* Greek */
    {0x0391, 'A'}, {0x0392, 'B'}, {0x0395, 'E'}, {0x0396, 'Z'},
    {0x0397, 'H'}, {0x0399, 'I'}, {0x039A, 'K'}, {0x039C, 'M'},
    {0x039D, 'N'}, {0x039F, 'O'}, {0x03A1, 'P'}, {0x03A4, 'T'},
    {0x03A5, 'Y'}, {0x03A7, 'X'},
    /* Cyrillic */
    {0x0410, 'A'}, {0x0412, 'B'}, {0x0415, 'E'}, {0x041A, 'K'},
    {0x041C, 'M'}, {0x041D, 'H'}, {0x041E, 'O'}, {0x0420, 'P'},
    {0x0421, 'C'}, {0x0422, 'T'}, {0x0423, 'Y'}, {0x0425, 'X'},
    {0x0406, 'I'}, {0x0408, 'J'}, {0x0405, 'S'},
    /* punctuation */
    {0x2018, '\''}, {0x2019, '\''}, {0x201A, ','}, {0x201B, '\''},
    {0x00B4, '\''}, {0x2032, '\''}, {0x201C, '"'}, {0x201D, '"'},
    {0x201E, '"'}, {0x201F, '"'}, {0x2033, '"'}, {0x2010, '-'},
    {0x2011, '-'}, {0x2012, '-'}, {0x2013, '-'}, {0x2014, '-'},
    {0x2015, '-'}, {0x2212, '-'}, {0x00D7, 'X'}, {0x2044, '/'},
    {0x00A6, '|'},
};

/* characters that look the same as one in the table above */
struct GlyphAlias {
    gunichar ch, glyph;
};

static const GlyphAlias glyph_aliases[] = {
    {0x0413, 0x0393}, /* Г */
    {0x041F, 0x03A0}, /* П */
    {0x0401, 0x00CB}, /* Ё */
    {0x0407, 0x00CF}, /* Ї */
    {0x1E9E, 0x00DF}, /* ẞ */
    {0x0110, 0x00D0}, /* Đ */
    {0x0218, 0x015E}, /* Ș */
    {0x021A, 0x0162}, /* Ț */
    {0x2022, 0x00B7}, /* • */
    {0x2661, 0x2665}, /* ♡ */
    {0x2606, 0x2605}, /* ☆ */
    {0x266B, 0x266A}, /* ♫ */
};

static unsigned char parse_row (const char * row)
{
    unsigned char bits = 0;
    for (int x = 0; x < PIXEL_FONT_WIDTH; x ++)
        bits = (bits << 1) | (row[x] == '#');

    return bits;
}

static void add_ascii (char c, Index<PixelChar> & chars)
{
    PixelChar pc = PixelChar ();
    pc.ascii = c;
    chars.append (pc);
}

static bool add_glyph (gunichar c, Index<PixelChar> & chars)
{
    for (auto & alias : skin_aliases)
    {
        if (alias.ch == c)
        {
            add_ascii (alias.ascii, chars);
            return true;
        }
    }

    for (auto & alias : glyph_aliases)
    {
        if (alias.ch == c)
        {
            c = alias.glyph;
            break;
        }
    }

    for (auto & glyph : glyphs)
    {
        if (glyph.ch == c)
        {
            PixelChar pc = PixelChar ();
            for (int y = 0; y < PIXEL_FONT_HEIGHT; y ++)
                pc.rows[y] = parse_row (glyph.rows[y]);

            chars.append (pc);
            return true;
        }
    }

    return false;
}

static bool add_accented (gunichar base, gunichar mark, Index<PixelChar> & chars)
{
    for (auto & accent : accents)
    {
        if (accent.ch != mark)
            continue;

        for (auto & glyph : short_glyphs)
        {
            if ((gunichar) glyph.ch != base)
                continue;

            PixelChar pc = PixelChar ();
            pc.rows[0] = parse_row (accent.row);
            for (int y = 1; y < PIXEL_FONT_HEIGHT; y ++)
                pc.rows[y] = parse_row (glyph.rows[y - 1]);

            chars.append (pc);
            return true;
        }
    }

    return false;
}

static bool add_char (gunichar c, Index<PixelChar> & chars)
{
    /* like the skins, we have only capital letters */
    c = g_unichar_toupper (c);

    if (c < 0x80)
    {
        add_ascii (c, chars);
        return true;
    }

    if (add_glyph (c, chars))
        return true;

    /* skip combining marks and invisible characters */
    switch (g_unichar_type (c))
    {
    case G_UNICODE_NON_SPACING_MARK:
    case G_UNICODE_ENCLOSING_MARK:
    case G_UNICODE_FORMAT:
        return true;
    default:
        break;
    }

    gunichar buf[G_UNICHAR_MAX_DECOMPOSITION_LENGTH];

    /* split into letter and accents; if there is no space for the accents then
     * leave them off (which is also the convention for Greek capital letters) */
    int len = g_unichar_fully_decompose (c, false, buf, aud::n_elems (buf));

    for (int i = 1; i < len; i ++)
    {
        if (add_accented (buf[0], buf[i], chars))
            return true;
    }

    /* otherwise try a simplified form, for example "..." for an ellipsis */
    if (len == 1 && buf[0] == c)
        len = g_unichar_fully_decompose (c, true, buf, aud::n_elems (buf));
    if (len == 1 && buf[0] == c)
        return false;

    for (int i = 0; i < len; i ++)
    {
        if (! add_char (buf[i], chars))
            return false;
    }

    return true;
}

bool pixel_font_convert (const char * text, Index<PixelChar> & chars)
{
    chars.clear ();

    /* combine letters and accents where possible */
    char * norm = g_utf8_normalize (text, -1, G_NORMALIZE_NFC);
    if (! norm)
        return false;

    bool success = true;
    for (const char * s = norm; * s && success; s = g_utf8_next_char (s))
        success = add_char (g_utf8_get_char (s), chars);

    g_free (norm);
    return success;
}
