#include "FastFlagsEditor.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QScrollArea>
#include <QLineEdit>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QFormLayout>

namespace Wavestrap {
namespace UI {

FastFlagsEditor::FastFlagsEditor(FastFlags::FastFlagsManager* manager, QWidget* parent)
    : QWidget(parent)
    , m_flagsManager(manager)
    , m_layout(nullptr)
    , m_tabWidget(nullptr)
    , m_searchEdit(nullptr)
    , m_refreshButton(nullptr)
{
    setupUI();
    setupCategoryTabs();
}

FastFlagsEditor::~FastFlagsEditor()
{
}

void FastFlagsEditor::setupUI()
{
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(16);

    // Header with search
    QHBoxLayout* headerLayout = new QHBoxLayout();
    
    QLabel* titleLabel = new QLabel("FastFlags Editor");
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    headerLayout->addWidget(titleLabel);

    headerLayout->addStretch();

    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("🔍 Search flags...");
    m_searchEdit->setMaximumWidth(300);
    headerLayout->addWidget(m_searchEdit);

    m_refreshButton = new QPushButton("🔄 Refresh");
    m_refreshButton->setMaximumWidth(100);
    headerLayout->addWidget(m_refreshButton);

    m_layout->addLayout(headerLayout);

    // Tab widget
    m_tabWidget = new QTabWidget();
    m_tabWidget->setDocumentMode(true);
    m_layout->addWidget(m_tabWidget);

    // Connect signals
    connect(m_searchEdit, &QLineEdit::textChanged, this, &FastFlagsEditor::onSearchChanged);
    connect(m_refreshButton, &QPushButton::clicked, this, &FastFlagsEditor::refreshFlags);
}

void FastFlagsEditor::setupCategoryTabs()
{
    QList<FastFlags::FlagCategory> categories = FastFlags::FastFlagsManager::getAllCategories();
    
    for (FastFlags::FlagCategory category : categories) {
        createCategoryTab(category);
    }
}

void FastFlagsEditor::createCategoryTab(FastFlags::FlagCategory category)
{
    QString categoryName = FastFlags::FastFlagsManager::getCategoryName(category);
    
    QScrollArea* scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setFrameStyle(QFrame::NoFrame);

    QWidget* tabContent = new QWidget();
    QVBoxLayout* tabLayout = new QVBoxLayout(tabContent);
    tabLayout->setSpacing(12);
    tabLayout->setContentsMargins(16, 16, 16, 16);

    // Get flags for this category
    QList<FastFlags::FastFlag> flags = m_flagsManager->getFlagsByCategory(category);
    
    for (const FastFlags::FastFlag& flag : flags) {
        createFlagWidget(flag, tabContent);
    }

    tabLayout->addStretch();
    scrollArea->setWidget(tabContent);
    m_tabWidget->addTab(scrollArea, categoryName);
}

void FastFlagsEditor::createFlagWidget(const FastFlags::FastFlag& flag, QWidget* parent)
{
    QGroupBox* flagGroup = new QGroupBox(flag.name);
    flagGroup->setCheckable(true);
    flagGroup->setChecked(flag.enabled);
    
    QVBoxLayout* groupLayout = new QVBoxLayout(flagGroup);
    
    QLabel* descLabel = new QLabel(flag.description);
    descLabel->setWordWrap(true);
    descLabel->setProperty("secondary", true);
    groupLayout->addWidget(descLabel);

    QHBoxLayout* valueLayout = new QHBoxLayout();
    valueLayout->addWidget(new QLabel("Value:"));
    
    QLineEdit* valueEdit = new QLineEdit(flag.value);
    valueEdit->setMaximumWidth(200);
    valueLayout->addWidget(valueEdit);
    valueLayout->addStretch();
    
    groupLayout->addLayout(valueLayout);

    // Connect signals
    connect(flagGroup, &QGroupBox::toggled, this, [this, flag](bool checked) {
        m_flagsManager->setFlagEnabled(flag.name, checked);
        emit flagsChanged();
    });

    connect(valueEdit, &QLineEdit::textChanged, this, [this, flag](const QString& text) {
        m_flagsManager->setFlag(flag.name, text);
        emit flagsChanged();
    });

    parent->layout()->addWidget(flagGroup);
}

void FastFlagsEditor::refreshFlags()
{
    // Clear all tabs and recreate
    while (m_tabWidget->count() > 0) {
        m_tabWidget->removeTab(0);
    }
    setupCategoryTabs();
}

void FastFlagsEditor::onSearchChanged(const QString& text)
{
    // Filter flags based on search
    // This is a simplified implementation
    // In a full implementation, you would filter the displayed flags
    Q_UNUSED(text);
}

} // namespace UI
} // namespace Wavestrap
