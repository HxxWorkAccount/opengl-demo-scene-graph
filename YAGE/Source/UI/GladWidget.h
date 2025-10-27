#pragma once
#include <QApplication>
#include <QOpenGLWidget>
#include <QSurfaceFormat>
#include <QKeyEvent>
#include <QDialog>
#include <QTimer>
#include <chrono>
#include <memory>

namespace YAGE::UI {

class GladWidget : public QOpenGLWidget
{
    // std::unique_ptr<Renderer::IOpenGLRenderer> m_renderer{};
    QTimer*                                    m_timer = nullptr;

    /* State */
    std::chrono::milliseconds m_intervalMs{0};
    std::chrono::steady_clock::time_point m_start{};

    /*====-------------- Copy Control --------------====*/
public:
    explicit GladWidget(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
    ~GladWidget();

    /*====-------------- Game Management --------------====*/
private:
    void StartRenderingLoop();
    void RenderingLoop();

    /*====-------------- QOpenGLWidget Events --------------====*/
protected:
    void initializeGL() override;
    void paintGL() override;
    void resizeGL(int w, int h) override;

    void keyPressEvent(QKeyEvent* event) override;
    void keyReleaseEvent(QKeyEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
};

}  // namespace YAGE::UI
