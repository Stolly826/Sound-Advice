#include "MainMenuPage.h"
#include "../Theme.h"

MainMenuPage::MainMenuPage() {
    titleLabel.setText("MixForge", juce::dontSendNotification);
    titleLabel.setFont(juce::FontOptions(48.0f, juce::Font::bold));
    titleLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(titleLabel);


    playlistsButton.onClick = [this] { if (onPlaylistsClicked)   onPlaylistsClicked(); };
    songsButton.onClick = [this] { if (onSongsClicked)       onSongsClicked(); };
    transitionsButton.onClick = [this] { if (onTransitionsClicked) onTransitionsClicked(); };

    // appearance only: big nav buttons with an icon left of the text
    playlistsButton  .getProperties().set("navIcon", "playlists");
    songsButton      .getProperties().set("navIcon", "songs");
    transitionsButton.getProperties().set("navIcon", "transitions");
    for (auto* b : { &playlistsButton, &songsButton, &transitionsButton })
    {
        b->getProperties().set("buttonStyle", "nav");
        b->setMouseCursor(juce::MouseCursor::PointingHandCursor);
    }

    addAndMakeVisible(playlistsButton);
    addAndMakeVisible(songsButton);
    addAndMakeVisible(transitionsButton);
}

void MainMenuPage::paint(juce::Graphics& g) {
    g.fillAll(Theme::appBackground);

    // decorative waveform behind the title, painted under every child so it never takes clicks
    const auto title = titleLabel.getBounds().toFloat();
    if (title.isEmpty())
        return;

    const float width  = juce::jmin((float)getWidth() - 40.0f, 760.0f);
    const float left   = (float)getWidth() * 0.5f - width * 0.5f;
    const float midY   = title.getCentreY();
    const float maxH   = 130.0f;
    const float step   = 6.0f;
    const float barW   = 2.5f;
    const int   bars   = (int)(width / step);

    juce::Path wave;
    for (int i = 0; i < bars; ++i)
    {
        const float p = (float)i / (float)juce::jmax(1, bars - 1);
        // a few sines mixed together look like audio, the envelope fades the ends out
        const float shape = 0.55f * std::abs(std::sin(p * 23.0f))
                          + 0.30f * std::abs(std::sin(p * 61.0f + 1.3f))
                          + 0.15f * std::abs(std::sin(p * 137.0f + 0.4f));
        const float envelope = std::sin(p * juce::MathConstants<float>::pi);
        const float h = juce::jmax(4.0f, maxH * shape * (0.25f + 0.75f * envelope));
        wave.addRoundedRectangle(left + (float)i * step, midY - h * 0.5f, barW, h, barW * 0.5f);
    }

    juce::ColourGradient gradient(Theme::cyan, left, midY, Theme::purple, left + width, midY, false);
    g.setGradientFill(gradient);
    g.setOpacity(0.13f);
    g.fillPath(wave);
}

void MainMenuPage::resized() {
    auto area = getLocalBounds().withSizeKeepingCentre(320, 300);

    titleLabel.setBounds(area.removeFromTop(60));
    area.removeFromTop(40);

    playlistsButton.setBounds(area.removeFromTop(55));
    area.removeFromTop(10);
    songsButton.setBounds(area.removeFromTop(55));
    area.removeFromTop(10);
    transitionsButton.setBounds(area.removeFromTop(55));
}
