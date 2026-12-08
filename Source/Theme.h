#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

// Shared colours, type sizes and small drawing helpers for the whole app.
// Change a colour here and every page picks it up.
namespace Theme
{
    // ── Palette ───────────────────────────────────────────────────────────────
    inline const juce::Colour appBackground  { 0xff121418 }; // page background
    inline const juce::Colour panel          { 0xff1C1F26 }; // sidebars, charts, bottom bar
    inline const juce::Colour card           { 0xff252A33 }; // rows, buttons, inputs
    inline const juce::Colour border         { 0xff2F3540 }; // subtle outlines and dividers
    inline const juce::Colour cyan           { 0xff22D3EE }; // primary accent, deck 1
    inline const juce::Colour purple         { 0xffA855F7 }; // secondary accent, deck 2

    inline const juce::Colour textPrimary    { 0xffF1F3F6 };
    inline const juce::Colour textSecondary  = textPrimary.withAlpha(0.6f); // artist, dates, durations
    inline const juce::Colour textMuted      = textPrimary.withAlpha(0.4f); // section headers

    // the accent for each deck: chart 1 is cyan, chart 2 is purple
    inline juce::Colour deckColour(bool isSecondDeck) { return isSecondDeck ? purple : cyan; }

    // ── Type scale ────────────────────────────────────────────────────────────
    inline constexpr float pageTitleSize = 28.0f;
    inline constexpr float itemNameSize  = 14.0f;
    inline constexpr float metaSize      = 12.0f;

    inline juce::FontOptions pageTitleFont() { return juce::FontOptions(pageTitleSize, juce::Font::bold); }
    inline juce::FontOptions monoFont(float h) { return juce::FontOptions(juce::Font::getDefaultMonospacedFontName(), h, juce::Font::plain); }

    inline constexpr float cornerRadius = 6.0f;

    // ── Drawing helpers ───────────────────────────────────────────────────────

    // A clean eighth note filling roughly the middle of area.
    inline void drawMusicNote(juce::Graphics& g, juce::Rectangle<float> area, juce::Colour colour)
    {
        const auto b     = area.withSizeKeepingCentre(area.getWidth() * 0.5f, area.getHeight() * 0.56f);
        const float headW = b.getWidth() * 0.62f;
        const float headH = headW * 0.72f;
        const float stemW = juce::jmax(1.5f, b.getWidth() * 0.11f);
        const float stemX = b.getX() + headW - stemW;

        juce::Path note;
        // tilted oval note head at the bottom left
        note.addEllipse(b.getX(), b.getBottom() - headH, headW, headH);
        note.applyTransform(juce::AffineTransform::rotation(-0.35f, b.getX() + headW * 0.5f,
                                                            b.getBottom() - headH * 0.5f));
        // stem up the right side of the head
        note.addRectangle(stemX, b.getY(), stemW, b.getHeight() - headH * 0.5f);

        // curved flag sweeping down from the top of the stem
        juce::Path flag;
        flag.startNewSubPath(stemX + stemW, b.getY());
        flag.cubicTo(stemX + stemW, b.getY() + b.getHeight() * 0.22f,
                     b.getRight(), b.getY() + b.getHeight() * 0.25f,
                     b.getRight() - b.getWidth() * 0.06f, b.getY() + b.getHeight() * 0.55f);
        flag.cubicTo(b.getRight() + b.getWidth() * 0.02f, b.getY() + b.getHeight() * 0.32f,
                     stemX + stemW, b.getY() + b.getHeight() * 0.30f,
                     stemX + stemW, b.getY() + b.getHeight() * 0.34f);
        flag.closeSubPath();
        note.addPath(flag);

        g.setColour(colour);
        g.fillPath(note);
    }

    // Placeholder artwork: a dark tile with a faint cyan to purple tint and a music note.
    inline void drawArtworkPlaceholder(juce::Graphics& g, juce::Rectangle<float> tile)
    {
        g.setColour(panel);
        g.fillRoundedRectangle(tile, 5.0f);

        juce::ColourGradient tint(cyan.withAlpha(0.22f), tile.getTopLeft(),
                                  purple.withAlpha(0.22f), tile.getBottomRight(), false);
        g.setGradientFill(tint);
        g.fillRoundedRectangle(tile, 5.0f);

        g.setColour(border);
        g.drawRoundedRectangle(tile.reduced(0.5f), 5.0f, 1.0f);

        drawMusicNote(g, tile, textPrimary.withAlpha(0.8f));
    }

    // Trash can that stays faint until its row is hovered.
    inline void drawTrashIcon(juce::Graphics& g, juce::Rectangle<float> b, bool rowHovered, bool iconHovered)
    {
        const auto colour = iconHovered ? juce::Colour(0xffF87171)
                          : textPrimary.withAlpha(rowHovered ? 0.85f : 0.25f);
        g.setColour(colour);
        const float cx = b.getCentreX(), w = b.getWidth(), top = b.getY(), h = b.getHeight();
        g.fillRoundedRectangle(cx - w * 0.15f, top,             w * 0.30f, h * 0.12f, 1.5f); // handle
        g.fillRoundedRectangle(cx - w * 0.42f, top + h * 0.15f, w * 0.84f, h * 0.12f, 1.5f); // lid
        g.fillRoundedRectangle(cx - w * 0.33f, top + h * 0.32f, w * 0.66f, h * 0.62f, 2.0f); // body
    }

    // Background for a list row: flat, with a thin divider along the bottom and a soft hover tint.
    inline void drawListRow(juce::Graphics& g, juce::Rectangle<int> bounds, bool hovered)
    {
        auto b = bounds.toFloat();
        g.setColour(hovered ? card.interpolatedWith(cyan, 0.06f) : card);
        g.fillRect(b);
        if (hovered)
        {
            g.setColour(cyan.withAlpha(0.8f));
            g.fillRect(b.withWidth(2.0f));
        }
        g.setColour(border);
        g.fillRect(b.withTop(b.getBottom() - 1.0f));
    }
}
