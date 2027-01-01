/*
 * pixel-font.h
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

#ifndef PIXEL_FONT_H
#define PIXEL_FONT_H

#include <libaudcore/index.h>

/* The bitmap fonts in Winamp skins contain only ASCII characters, drawn as
 * capital letters on a grid of 5x6 pixels (the fifth column is normally left
 * empty as spacing). This is a supplementary font in the same style, which
 * covers Greek, Cyrillic, and the accented Latin letters. */

#define PIXEL_FONT_WIDTH 5
#define PIXEL_FONT_HEIGHT 6

struct PixelChar
{
    /* if nonzero, use this character from the skin and ignore <rows> */
    char ascii;
    /* one bit per pixel; the leftmost pixel is (1 << (PIXEL_FONT_WIDTH - 1)) */
    unsigned char rows[PIXEL_FONT_HEIGHT];
};

/* Converts UTF-8 text to a list of characters to draw.
 * Returns false if some of the text cannot be displayed in this style. */
bool pixel_font_convert (const char * text, Index<PixelChar> & chars);

#endif // PIXEL_FONT_H
