#include "PlaylistRow.h"
#include "../Theme.h"

// ─── TrashButton ──────────────────────────────────────────────────────────────

void PlaylistRow::TrashButton::paintButton(juce::Graphics& g, bool highlighted, bool /*down*/)
{
    // faint until the row is hovered
    const auto* row = getParentComponent();
    Theme::drawTrashIcon(g, getLocalBounds().toFloat().reduced(7.0f),
                         row != nullptr && row->isMouseOver(true), highlighted);
}

// ─── PlaylistRow ──────────────────────────────────────────────────────────────

static juce::String formatDate(juce::Time t)
{
    return t.toString(true, false, false, false); // date only
}

PlaylistRow::PlaylistRow(const Playlist& data) : playlist(data)
{
    setMouseCursor(juce::MouseCursor::PointingHandCursor);

    nameLabel.setFont(juce::FontOptions(Theme::itemNameSize + 1.0f, juce::Font::bold));
    nameLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(nameLabel);

    dateLabel.setFont(juce::FontOptions(Theme::metaSize));
    dateLabel.setColour(juce::Label::textColourId, Theme::textSecondary);
    dateLabel.setJustificationType(juce::Justification::centredRight);
    dateLabel.setInterceptsMouseClicks(false, false);
    addAndMakeVisible(dateLabel);

    trashButton.onClick = [this] { if (onDeleteClicked) onDeleteClicked(); };
    addAndMakeVisible(trashButton);

    update(data);
}

void PlaylistRow::update(const Playlist& data)
{
    playlist = data;
    nameLabel.setText(data.name, juce::dontSendNotification);
    dateLabel.setText(formatDate(data.lastUpdated), juce::dontSendNotification);
}

void PlaylistRow::paint(juce::Graphics& g)
{
    // flat row with a thin divider
    Theme::drawListRow(g, getLocalBounds(), hovered);

    // Icon area (left)
    const int iconSize = 40;
    const int iconX    = 12;
    const int iconY    = (getHeight() - iconSize) / 2;

    if (!playlist.image.isNull())
    {
        // Clip to a rounded rect before drawing
        juce::Path clip;
        clip.addRoundedRectangle((float)iconX, (float)iconY, (float)iconSize, (float)iconSize, 4.0f);
        g.saveState();
        g.reduceClipRegion(clip);
        g.setOpacity(1.0f); // otherwise it uses the border colour's 30% alpha and looks grayed out
        g.drawImageWithin(playlist.image, iconX, iconY, iconSize, iconSize,
                          juce::RectanglePlacement::centred | juce::RectanglePlacement::fillDestination);
        g.restoreState();
    }
    else
    {
        // Music note placeholder
        Theme::drawArtworkPlaceholder(g, { (float)iconX, (float)iconY, (float)iconSize, (float)iconSize });
    }
}

void PlaylistRow::resized()
{
    const int iconSize = 40;
    const int iconX    = 12;
    const int trashW   = 32;
    const int dateW    = 100;
    const int pad      = 8;

    auto area = getLocalBounds().reduced(pad);
    area.removeFromLeft(iconX + iconSize + pad); // skip icon column

    trashButton.setBounds(area.removeFromRight(trashW).withSizeKeepingCentre(trashW, trashW));
    area.removeFromRight(pad);
    dateLabel.setBounds(area.removeFromRight(dateW));
    area.removeFromRight(pad);
    nameLabel.setBounds(area);
}

void PlaylistRow::mouseUp(const juce::MouseEvent& e)
{
    // Ignore clicks that land on the trash button (it handles those itself).
    if (!trashButton.getBounds().contains(e.getPosition()))
        if (onClicked) onClicked();
}

void PlaylistRow::mouseEnter(const juce::MouseEvent&) { hovered = true;  repaint(); }
void PlaylistRow::mouseExit(const juce::MouseEvent&)  { hovered = false; repaint(); }
