#include "Sidebar.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>
#include <QListWidgetItem>
#include <QIcon>
#include <QFont>

namespace Wavestrap {
namespace UI {

Sidebar::Sidebar(QWidget* parent)
    : QWidget(parent)
    , m_layout(nullptr)
    , m_logoLabel(nullptr)
    , m_navigationList(nullptr)
    , m_applyButton(nullptr)
    , m_restoreButton(nullptr)
    , m_savePresetButton(nullptr)
    , m_importButton(nullptr)
    , m_exportButton(nullptr)
    , m_themeButton(nullptr)
{
    setupUI();
    setupConnections();
}

Sidebar::~Sidebar()
{
}

void Sidebar::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(16, 20, 16, 20);
    m_layout->setSpacing(12);

    // Logo/Title
    m_logoLabel = new QLabel("Wavestrap");
    QFont logoFont = m_logoLabel->font();
    logoFont.setPointSize(24);
    logoFont.setBold(true);
    m_logoLabel->setFont(logoFont);
    m_logoLabel->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(m_logoLabel);

    QLabel* subtitleLabel = new QLabel("FastFlags Manager");
    QFont subtitleFont = subtitleLabel->font();
    subtitleFont.setPointSize(10);
    subtitleLabel->setFont(subtitleFont);
    subtitleLabel->setAlignment(Qt::AlignCenter);
    subtitleLabel->setProperty("secondary", true);
    m_layout->addWidget(subtitleLabel);

    m_layout->addSpacing(20);

    // Navigation
    m_navigationList = new QListWidget();
    m_navigationList->setFrameStyle(QFrame::NoFrame);
    m_navigationList->setIconSize(QSize(24, 24));
    m_navigationList->setSpacing(4);

    QListWidgetItem* flagsItem = new QListWidgetItem("⚡ FastFlags");
    flagsItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_navigationList->addItem(flagsItem);

    QListWidgetItem* profilesItem = new QListWidgetItem("📁 Profiles");
    profilesItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_navigationList->addItem(profilesItem);

    QListWidgetItem* settingsItem = new QListWidgetItem("⚙️ Settings");
    settingsItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_navigationList->addItem(settingsItem);

    m_layout->addWidget(m_navigationList);

    m_layout->addSpacing(20);

    // Action buttons
    m_applyButton = new QPushButton("Apply Flags");
    m_applyButton->setMinimumHeight(40);
    m_layout->addWidget(m_applyButton);

    m_restoreButton = new QPushButton("Restore Default");
    m_restoreButton->setMinimumHeight(40);
    m_layout->addWidget(m_restoreButton);

    m_layout->addSpacing(12);

    m_savePresetButton = new QPushButton("💾 Save Preset");
    m_savePresetButton->setMinimumHeight(36);
    m_layout->addWidget(m_savePresetButton);

    m_importButton = new QPushButton("📥 Import");
    m_importButton->setMinimumHeight(36);
    m_layout->addWidget(m_importButton);

    m_exportButton = new QPushButton("📤 Export");
    m_exportButton->setMinimumHeight(36);
    m_layout->addWidget(m_exportButton);

    m_layout->addStretch();

    // Theme button
    m_themeButton = new QPushButton("🎨 Change Theme");
    m_themeButton->setMinimumHeight(36);
    m_layout->addWidget(m_themeButton);
}

void Sidebar::setupConnections()
{
    connect(m_navigationList, &QListWidget::currentRowChanged, this, [this](int row) {
        emit pageChanged(row);
    });

    connect(m_applyButton, &QPushButton::clicked, this, &Sidebar::applyFlagsClicked);
    connect(m_restoreButton, &QPushButton::clicked, this, &Sidebar::restoreDefaultClicked);
    connect(m_savePresetButton, &QPushButton::clicked, this, &Sidebar::savePresetClicked);
    connect(m_importButton, &QPushButton::clicked, this, &Sidebar::importPresetClicked);
    connect(m_exportButton, &QPushButton::clicked, this, &Sidebar::exportPresetClicked);
    connect(m_themeButton, &QPushButton::clicked, this, &Sidebar::themeChanged);

    // Select first item by default
    m_navigationList->setCurrentRow(0);
}

} // namespace UI
} // namespace Wavestrap
