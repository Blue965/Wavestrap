#pragma once

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QListWidget>

namespace Wavestrap {
namespace UI {

/**
 * @brief Elegant sidebar navigation
 * 
 * Modern sidebar with navigation buttons and action controls.
 */
class Sidebar : public QWidget {
    Q_OBJECT

public:
    Sidebar(QWidget* parent = nullptr);
    ~Sidebar();

signals:
    void pageChanged(int index);
    void applyFlagsClicked();
    void restoreDefaultClicked();
    void savePresetClicked();
    void importPresetClicked();
    void exportPresetClicked();
    void themeChanged();

private:
    void setupUI();
    void setupConnections();

    QVBoxLayout* m_layout;
    QLabel* m_logoLabel;
    QListWidget* m_navigationList;
    QPushButton* m_applyButton;
    QPushButton* m_restoreButton;
    QPushButton* m_savePresetButton;
    QPushButton* m_importButton;
    QPushButton* m_exportButton;
    QPushButton* m_themeButton;
};

} // namespace UI
} // namespace Wavestrap
