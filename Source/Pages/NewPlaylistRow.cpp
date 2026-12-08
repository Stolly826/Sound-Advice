#include "NewPlaylistRow.h"
#include "../Theme.h"

NewPlaylistRow::NewPlaylistRow(const juce::String& label) : rowLabel(label)
{
    setMouseCursor(juce::MouseCursor::PointingHandCursor);
}

void NewPlaylistRow::paint(juce::Graphics& g)
{
    // reads as a button: dashed cyan outline, cyan plus and label
    auto bounds = getLocalBounds().toFloat().reduced(1.5f, 4.0f);

    g.setColour(Theme::cyan.withAlpha(hovered ? 0.10f : 0.03f));
    g.fillRoundedRectangle(bounds, Theme::cornerRadius);

    juce::Path outline;
    outline.addRoundedRectangle(bounds, Theme::cornerRadius);
    juce::Path dashed;
    const float dashes[] = { 5.0f, 4.0f };
    juce::PathStrokeType(1.2f).createDashedStroke(dashed, outline, dashes, 2);
    g.setColour(Theme::cyan.withAlpha(hovered ? 0.9f : 0.5f));
    g.fillPath(dashed);

    const auto colour = Theme::cyan.withAlpha(hovered ? 1.0f : 0.85f);
    const auto text   = rowLabel.trim();
    const auto font   = juce::Font(juce::FontOptions(14.0f, juce::Font::bold));
    const float r     = 6.0f;
    const float gap   = 10.0f;
    const float textW = juce::GlyphArrangement::getStringWidth(font, text);

    // plus and label centred together
    const float x0 = bounds.getCentreX() - (r * 2.0f + gap + textW) * 0.5f;
    const float cx = x0 + r;
    const float cy = bounds.getCentreY();
    g.setColour(colour);
    g.fillRoundedRectangle(cx - r, cy - 1.0f, r * 2.0f, 2.0f, 1.0f);
    g.fillRoundedRectangle(cx - 1.0f, cy - r, 2.0f, r * 2.0f, 1.0f);

    g.setFont(font);
    g.drawText(text, juce::Rectangle<float>(cx + r + gap, bounds.getY(), textW + 4.0f, bounds.getHeight()),
               juce::Justification::centredLeft, false);
}

void NewPlaylistRow::mouseUp(const juce::MouseEvent&)
{
    if (onClick) onClick();
}

void NewPlaylistRow::mouseEnter(const juce::MouseEvent&)
{
    hovered = true;
    repaint();
}

void NewPlaylistRow::mouseExit(const juce::MouseEvent&)
{
    hovered = false;
    repaint();
}
