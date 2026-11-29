#include "mainwindow.h"
#include "DrawArea.h"
#include <QPainterPath>

DrawArea::DrawArea(QWidget *parent)
    : QWidget{parent},
      xmin(-8.),
      xmax(8.),
      ymin(-6.),
      ymax(6.),
      initialUpdate(true),
      computed(false),
      a(0.),
      b(0.),
      c(0.),
      catchedPoint(-1)
{
    setMouseTracking(true);
}

void DrawArea::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.fillRect(
        QRect(0, 0, width(), height()),
        QBrush(Qt::lightGray)
    );
    if (initialUpdate) {
        int w = width();
        int h = height();
        if (w > 0 && h > 0) {
            initialUpdate = false;
            double aspect = double(h)/double(w);
            double dy = (xmax - xmin)*aspect;
            ymin = (-dy)/2.;
            ymax = ymin + dy;
            mainWindow->showCoordinates(
                xmin, xmax, ymin, ymax
            );
        }
    }
    drawCoordSystem(&painter);
    painter.setRenderHints(QPainter::Antialiasing);
    if (computed)
        drawPolynomial(&painter);
    drawPoints(&painter);
}

void DrawArea::drawCoordSystem(QPainter* painter) {
    QPen grayPen(Qt::gray, 1);
    QPen blackPen(Qt::black, 3);
    painter->setPen(grayPen);
    for (int x = int(xmin); x <= int(xmax); ++x) {
        painter->drawLine(
            mapToPixels(R2Point(x, ymin)),
            mapToPixels(R2Point(x, ymax))
        );
    }
    for (int y = int(ymin); y <= int(ymax); ++y) {
        painter->drawLine(
            mapToPixels(R2Point(xmin, y)),
            mapToPixels(R2Point(xmax, y))
        );
    }

    painter->setPen(blackPen);
    painter->drawLine(
        mapToPixels(R2Point(xmin, 0.)),
        mapToPixels(R2Point(xmax, 0.))
    );
    painter->drawLine(
        mapToPixels(R2Point(0., ymin)),
        mapToPixels(R2Point(0., ymax))
    );
}

void DrawArea::drawPoints(QPainter* painter) {
    QPen redPen(Qt::red);
    QBrush redBrush(Qt::red);

    // Compute a point radius in pixels that
    // corresponds to mathematical radius = 0.15
    double r = 0.15;    // Mathematical radius
    QPointF p0 = mapToPixels(R2Point(0., 0.));
    QPointF p1 = mapToPixels(R2Point(r, 0.));
    double radius = p1.x() - p0.x(); // Pixel radius

    painter->setPen(redPen);
    painter->setBrush(redBrush);
    for (const auto& t: points) {
        QPointF p = mapToPixels(t);
        painter->drawEllipse(
            p, radius, radius
        );
    }
}

void DrawArea::resizeEvent(QResizeEvent*) {
    //... computeYMax();
    int w = width();
    int h = height();
    if (w == 0 || h == 0)
        return;
    double aspect = double(h)/double(w);
    double dy = (xmax - xmin)*aspect;
    double yCenter = (0. - ymin)/(ymax - ymin);
    ymin = (-dy)*yCenter;
    ymax = ymin + dy;
    mainWindow->showCoordinates(
        xmin, xmax, ymin, ymax
    );
}

void DrawArea::computeYMax() {
    int w = width();
    int h = height();
    if (w == 0 || h == 0)
        return;
    double aspect = double(h)/double(w);
    double dy = (xmax - xmin)*aspect;
    ymax = ymin + dy;
}

void DrawArea::onDraw() {
    changeCoordinates();
    if (points.size() >= 3)
        computePolynomial();
    update();
}

void DrawArea::onClear() {
    points.clear();
    computed = false;
    update();
}

void DrawArea::changeCoordinates() {
    double x0 = mainWindow->xmin;
    double x1 = mainWindow->xmax;
    if (x0 < x1) {
        xmin = x0;
        xmax = x1;
    }
    ymin = mainWindow->ymin;
    computeYMax();
    mainWindow->showCoordinates(
        xmin, xmax, ymin, ymax
    );
}

void DrawArea::mousePressEvent(QMouseEvent* e) {
    QPointF p = e->pos();
    R2Point t = mapFromPixels(p);

    int idx = findPoint(t);
    if(idx >= 0){
        setCursor(Qt::ClosedHandCursor);
        catchedPoint = idx;
    }else{
        setCursor(Qt::ArrowCursor);
    }
}

void DrawArea::mouseReleaseEvent(QMouseEvent* e) {
    QPointF p = e->pos();
    R2Point t = mapFromPixels(p);
    if(catchedPoint < 0){
        points.push_back(t);
    }else{
        points[catchedPoint] = t;
        if(computed && catchedPoint < 3){
            computePolynomial();
        }
    }
    catchedPoint = (-1);
    update();
}

void DrawArea::mouseMoveEvent(QMouseEvent* e) {
    QPointF p = e->pos();
    R2Point t = mapFromPixels(p);

    if(catchedPoint < 0){
        int idx = findPoint(t);
        if(idx >= 0){
            setCursor(Qt::OpenHandCursor);
        }else{
            setCursor(Qt::ArrowCursor);
        }
    }else{
        //Drag the catch point the new position
        points[catchedPoint] = t;
        if(catchedPoint < 3 && computed){
            computePolynomial();
        }
        update();
    }



}

void DrawArea::computePolynomial() {
    if (points.size() < 3) {
        computed = false;
        return;
    }
    // The formulas below are obtained
    // by SageMath, using the following script:
    /*
    var("x0 x1 x2 y0 y1 y2")
    var("a b c")
    f = a*x^2 + b*x + c
    eq0 = (f(x=x0) == y0)
    eq1 = (f(x=x1) == y1)
    eq2 = (f(x=x2) == y2)
    res = solve([eq0, eq1, eq2], [a, b, c])
    print(res[0][0])    # The value of a
    print(res[0][1])    # The value of b
    print(res[0][2])    # The value of c
    */

    double x0 = points[0].x,
           x1 = points[1].x,
           x2 = points[2].x;
    double y0 = points[0].y,
           y1 = points[1].y,
           y2 = points[2].y;
    a = ((x1 - x2)*y0 - x0*(y1 - y2)
         + x2*y1 - x1*y2)/(x0*x0*(x1 - x2)
         + x1*x1*x2 - x1*x2*x2
         - (x1*x1 - x2*x2)*x0);
    b = (x0*x0*(y1 - y2) - x2*x2*y1
         + x1*x1*y2 - (x1*x1 - x2*x2)*y0)/
         (x0*x0*(x1 - x2) + x1*x1*x2
         - x1*x2*x2 - (x1*x1 - x2*x2)*x0);
    c = -((x2*y1 - x1*y2)*x0*x0
        - (x2*x2*y1 - x1*x1*y2)*x0
        - (x1*x1*x2 - x1*x2*x2)*y0)/
          (x0*x0*(x1 - x2) + x1*x1*x2
          - x1*x2*x2 - (x1*x1 - x2*x2)*x0);
    computed = true;
}

void DrawArea::drawPolynomial(QPainter* painter) {
    if (!computed)
        return;
    QPainterPath path;
    double dx = 0.01;
    double x = xmin;
    double y = (a*x + b)*x + c;
    path.moveTo(mapToPixels(R2Point(x, y)));
    while (x < xmax) {
        x += dx;
        y = (a*x + b)*x + c;
        path.lineTo(mapToPixels(R2Point(x, y)));
    }
    QPen bluePen(Qt::blue, 3);
    painter->setPen(bluePen);
    painter->setBrush(Qt::NoBrush);
    painter->drawPath(path);
}


int DrawArea::findPoint(const R2Point& t) const{
    double distThresh = 0.05;
    for(int i=0; i < int(points.size()); ++i){
        if(t.distance(points[i]) <= distThresh){
            return i;
        }
    }
    return(-1);
}
