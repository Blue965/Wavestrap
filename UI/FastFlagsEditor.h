#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QScrollArea>
#include <QLineEdit>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include "../FastFlags/FastFlagsManager.h"

namespace Wavestrap {
namespace UI {

/**
 * @brief FastFlags editor with category tabs
 * 
 * Organized editor with tabs for different flag categories.
 */
class FastFlagsEditor : public QWidget {
    Q_OBJECT

public:
    FastFlagsEditor(FastFlags::FastFlagsManager* manager, QWidget* parent = nullptr);
    ~FastFlagsEditor();

signals:
    void flagsChanged();

private slots:
    void onSearchChanged(const QString& text);
    void onFlagToggled(const QString& flagName, bool enabled);
    void onFlagValueChanged(const QString& flagName, const QString& value);

private:
    void setupUI();
    void setupCategoryTabs();
    void createCategoryTab(FastFlags::FlagCategory category);
    void createFlagWidget(const FastFlags::FastFlag& flag, QWidget* parent);
    void refreshFlags();

    FastFlags::FastFlagsManager* m_flagsManager;
    QVBoxLayout* m_layout;
    QTabWidget* m_tabWidget;
    QLineEdit* m_searchEdit;
    QPushButton* m_refreshButton;
};

} // namespace UI
} // namespace Wavestrap
