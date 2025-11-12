#ifndef TREEDELETION_H
#define TREEDELETION_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>
#include <QPropertyAnimation>
#include <QSequentialAnimationGroup>
#include <QTimer>
#include <QVector>
#include <QGraphicsOpacityEffect>
#include <QComboBox>
#include <QTextEdit>
#include <QScrollArea>
#include <QSlider>

class TreeCanvas;

// Tree Node structure
struct TreeNodeDel {
    int value;
    TreeNodeDel *left;
    TreeNodeDel *right;
    int x, y;  // Position for drawing
    bool isHighlighted;
    bool isToDelete;
    bool isReplacement;

    TreeNodeDel(int val) : value(val), left(nullptr), right(nullptr),
        x(0), y(0), isHighlighted(false), isToDelete(false),
        isReplacement(false) {}
};

class TreeDeletion : public QWidget
{
    Q_OBJECT

    friend class TreeCanvas;

public:
    explicit TreeDeletion(QWidget *parent = nullptr);
    ~TreeDeletion();

signals:
    void backToOperations();

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void onBackClicked();
    void onDeleteClicked();
    void onInsertClicked();
    void onClearClicked();
    void onSearchClicked();
    void onZoomChanged(int value);

private:
    void setupUI();
    void insertNode(int value);
    void deleteNode(int value);
    void animateDeletion(int value);
    TreeNodeDel* deleteNodeHelper(TreeNodeDel* node, int value, bool &found);
    TreeNodeDel* findMin(TreeNodeDel* node);
    void calculateNodePositions(TreeNodeDel *node, int x, int y, int horizontalSpacing);
    void drawTree(QPainter &painter, TreeNodeDel *node);
    void drawNode(QPainter &painter, TreeNodeDel *node);
    void drawEdge(QPainter &painter, int x1, int y1, int x2, int y2);
    void clearTree(TreeNodeDel *node);
    void resetHighlights(TreeNodeDel *node);
    void animateSearch(int value, int step);
    TreeNodeDel* findNode(TreeNodeDel* node, int value);
    int countChildren(TreeNodeDel* node);
    int getTreeHeight(TreeNodeDel* node);
    int countNodes(TreeNodeDel* node);
    void searchNode(int value);
    QVector<int> traverseDFS(TreeNodeDel* node);
    QVector<int> traverseBFS(TreeNodeDel* node);
    void renderTree(QPainter &painter, const QRect &area);
    void updateCanvasMetrics();
    double zoomFactor() const { return m_zoomFactor; }

    // UI Components
    QPushButton *backButton;
    QPushButton *deleteButton;
    QPushButton *insertButton;
    QPushButton *clearButton;
    QPushButton *searchButton;
    QLineEdit *deleteInputField;
    QLineEdit *insertInputField;
    QLineEdit *searchInputField;
    QLabel *titleLabel;
    QLabel *instructionLabel;
    QLabel *statusLabel;
    QComboBox *traversalCombo;
    QTextEdit *traversalResultDisplay;
    QScrollArea *canvasScrollArea;
    TreeCanvas *canvasView;
    QSlider *zoomSlider;
    QLabel *zoomValueLabel;

    // Tree data
    TreeNodeDel *root;

    // Animation
    QTimer *animationTimer;
    QVector<TreeNodeDel*> searchPath;
    int currentSearchStep;
    bool isAnimating;

    // Drawing constants
    const int NODE_RADIUS = 25;
    const int LEVEL_HEIGHT = 80;
    const int CANVAS_TOP_MARGIN = 60;

    // Canvas metrics
    double m_zoomFactor;
    int m_baseCanvasWidth;
    int m_baseCanvasHeight;
};

#endif // TREEDELETION_H
