#include "PlaylistsSidebarContent.h"
#include "../Theme.h"

void PlaylistsSidebarContent::updatePlaylists(const juce::Array<Playlist>& all)
{
    items = all;
    hoveredIndex = -1;
    repaint();
}

int PlaylistsSidebarContent::visibleCount() const
{
    const int maxH = (int)(getHeight() * kFillRatio);
    return juce::jmin(maxH / kItemHeight, items.size());
}

int PlaylistsSidebarContent::getItemIndexAt(juce::Point<int> pos) const
{
    int y = 0;
    for (int i = 0; i < visibleCount(); ++i)
    {
        if (juce::Rectangle<int>(4, y, getWidth() - 8, kItemHeight - 4).contains(pos))
            return i;
        y += kItemHeight;
    }
    return -1;
}

void PlaylistsSidebarContent::paint(juce::Graphics& g)
{
    int y = 0;
    for (int i = 0; i < visibleCount(); ++i)
    {
        auto row = juce::Rectangle<int>(4, y, getWidth() - 8, kItemHeight - 4);

        const bool hot = i == hoveredIndex;
        if (hot)
        {
            // highlighted item: card fill with a cyan bar on the left edge
            g.setColour(Theme::card);
            g.fillRoundedRectangle(row.toFloat(), 4.0f);
            g.setColour(Theme::cyan);
            g.fillRoundedRectangle(row.toFloat().withWidth(3.0f), 1.5f);
        }

        g.setColour(Theme::textPrimary.withAlpha(hot ? 1.0f : 0.85f));
        g.setFont(juce::FontOptions(13.0f, juce::Font::bold));
        g.drawText(items[i].name, row.reduced(10, 0), juce::Justification::centredLeft, true);

        y += kItemHeight;
    }
}

void PlaylistsSidebarContent::mouseMove(const juce::MouseEvent& e)
{
    const int idx = getItemIndexAt(e.getPosition());
    setMouseCursor(idx >= 0 ? juce::MouseCursor::PointingHandCursor
                            : juce::MouseCursor::NormalCursor);
    if (idx != hoveredIndex) { hoveredIndex = idx; repaint(); }
}

void PlaylistsSidebarContent::mouseExit(const juce::MouseEvent&)
{
    hoveredIndex = -1;
    setMouseCursor(juce::MouseCursor::NormalCursor);
    repaint();
}

void PlaylistsSidebarContent::mouseUp(const juce::MouseEvent& e)
{
    const int idx = getItemIndexAt(e.getPosition());
    if (idx >= 0 && onItemClicked)
        onItemClicked(idx);
}
