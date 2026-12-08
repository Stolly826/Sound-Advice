#include "Sidebar.h"
#include "Theme.h"

Sidebar::Sidebar() {
    appNameLabel.setText("MixForge", juce::dontSendNotification);
    appNameLabel.setFont(juce::FontOptions(18.0f, juce::Font::bold));
    appNameLabel.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(appNameLabel);

    backButton.onClick = [this] { if (onBackClicked) onBackClicked(); };
    backButton.getProperties().set("buttonStyle", "link"); // appearance only: low-key text link
    backButton.setMouseCursor(juce::MouseCursor::PointingHandCursor);
    addAndMakeVisible(backButton);
}

void Sidebar::setPageContent(juce::Component* content) {
    if (pageContent != nullptr)
        removeChildComponent(pageContent);

    pageContent = content;

    if (pageContent != nullptr) {
        addAndMakeVisible(pageContent);
        resized();
    }
}

void Sidebar::paint(juce::Graphics& g) {
    g.fillAll(Theme::panel);

    // Right-edge separator
    g.setColour(Theme::border);
    g.drawVerticalLine(getWidth() - 1, 0.0f, (float)getHeight());
}

void Sidebar::resized() {
    auto area = getLocalBounds().reduced(12, 16);

    appNameLabel.setBounds(area.removeFromTop(40));
    area.removeFromTop(4);
    backButton.setBounds(area.removeFromTop(26));
    area.removeFromTop(10);

    if (pageContent != nullptr)
        pageContent->setBounds(area);
}
