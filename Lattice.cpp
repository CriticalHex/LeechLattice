#include "Lattice.h"

using namespace std;

double dist(sf::Vector2f p1, sf::Vector2f p2) {
  return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

static sf::Color lerpColor(const sf::Color &color1, const sf::Color &color2,
                           float t) {
  float r = color1.r + t * (color2.r - color1.r);
  float g = color1.g + t * (color2.g - color1.g);
  float b = color1.b + t * (color2.b - color1.b);
  return sf::Color(r, g, b, 100);
}

static sf::Color getColor(float t) {
  const float hue_range = 360.0f;
  float hue = fmod(t / 5.0f, 1.0f) * hue_range;
  int i = int(hue / 60) % 6;
  float f = hue / 60 - i;

  sf::Color colors[] = {sf::Color::Red,  sf::Color::Yellow, sf::Color::Green,
                        sf::Color::Cyan, sf::Color::Blue,   sf::Color::Magenta};

  sf::Color color1 = colors[i];
  sf::Color color2 = colors[(i + 1) % 6];
  return lerpColor(color1, color2, f);
}

Lattice::Lattice(int x, int y, int width, int height, int frequencyBand) {
  _position = sf::Vector2f(x, y);
  _width = width;
  _height = height;
  _frequencyBand = frequencyBand;
}

Lattice::~Lattice() {}

void Lattice::rotate(float dx, float dy) {
  _rotationY += dx * 0.01f;
  _rotationX += dy * 0.01f;
}

sf::Vector2f Lattice::project3Dto2D(sf::Vector3f point) {
  // Rotate around Y axis
  float x1 = point.x * cos(_rotationY) - point.z * sin(_rotationY);
  float z1 = point.x * sin(_rotationY) + point.z * cos(_rotationY);

  // Rotate around X axis
  float y2 = point.y * cos(_rotationX) - z1 * sin(_rotationX);
  float z2 = point.y * sin(_rotationX) + z1 * cos(_rotationX);

  // Perspective projection
  float scale = _zoom / (_zoom + z2); 
  return sf::Vector2f(_position.x + x1 * scale, _position.y + y2 * scale);
}

void Lattice::computeProjectedVectors(double time) {
  for (int i = 0; i < 24; i++) {
    if (_elevenCycle[i][0] == 0) {
      _projectedVectors[0][i] = 0;
      _projectedVectors[1][i] = 0;
      _projectedVectors[2][i] = 0;
    } else if (_elevenCycle[i][0] == 1) {
      _projectedVectors[0][i] =
          cos(2 * M_PI * (_elevenCycle[i][1] / 11 + time)) / _normalizer;
      _projectedVectors[1][i] =
          -sin(2 * M_PI * (_elevenCycle[i][1] / 11 + time)) / _normalizer;
      _projectedVectors[2][i] =
          cos(4 * M_PI * (_elevenCycle[i][1] / 11 + time)) / _normalizer; // Double frequency for Z
    } else if (_elevenCycle[i][0] == 2) {
      _projectedVectors[0][i] =
          cos(2 * M_PI * (_elevenCycle[i][1] / 11 - time)) / _normalizer;
      _projectedVectors[1][i] =
          -sin(2 * M_PI * (_elevenCycle[i][1] / 11 - time)) / _normalizer;
      _projectedVectors[2][i] =
          cos(4 * M_PI * (_elevenCycle[i][1] / 11 - time)) / _normalizer; // Double frequency for Z
    }
  }
}

void Lattice::computeProjectedPoints() {
  for (int i = 0; i < 100; i++) {
    double u = 0;
    double v = 0;
    double w = 0;
    for (int j = 0; j < 24; j++) {
      u += _points[i][j] * _projectedVectors[0][j];
      v += _points[i][j] * _projectedVectors[1][j];
      w += _points[i][j] * _projectedVectors[2][j];
    }
    // Scale appropriately for 3D view
    float scale = _height / 4.f;
    _projectedPoints[i].x = scale * v;
    _projectedPoints[i].y = scale * u;
    _projectedPoints[i].z = scale * w;
  }
}

void Lattice::draw(sf::RenderWindow &window) {
  drawLines(window);
  // drawPoints(window);
  // window.draw(_sprite);
}

void Lattice::drawLines(sf::RenderWindow &window) {
  int i, j, n;
  for (n = 0; n < 1100; n++) {
    i = _edges[n][0];
    j = _edges[n][1];
    sf::VertexArray vx(sf::PrimitiveType::Lines, 2);
    vx[0] = sf::Vertex(project3Dto2D(_projectedPoints[i]), _color);
    vx[1] = sf::Vertex(project3Dto2D(_projectedPoints[j]), _color);
    window.draw(vx);
  }
}

void Lattice::drawPoints(sf::RenderWindow &window) {
  int i, j, n;
  for (n = 0; n < 100; n++) {
    sf::CircleShape circle(2);
    circle.setOrigin(circle.getRadius(), circle.getRadius());
    circle.setPosition(project3Dto2D(_projectedPoints[n]));
    window.draw(circle);
  }
}

void Lattice::update(double time) {
  computeProjectedVectors(time);
  computeProjectedPoints();
  _color = getColor(time);
}

// void Lattice::printPoints() {
//   for (int i = 0; i < _points.size(); i++) {
//     cout << "{";
//     for (int j = 0; j < _points[i].size(); j++) {
//       cout << _points[i][j] << ", ";
//     }
//     cout << "\b\b}," << endl;
//   }
//   cout << endl << endl << endl;
// }

// void Lattice::printEdges() {
//   sf::Vector2f v;
//   for (int i = 0; i < 1100; i++) {
//     v = _edges[i];
//     cout << "{" << v.x << ", " << v.y << "}, ";
//   }
//   cout << endl << endl << endl;
// }

// void Lattice::createPoints() {
//   vector<int> t(24);
//   for (int i = 0; i < 24; i++) {
//     t[i] = (i == 0 || i == 4) ? 4 : 0;
//   }
//   _points.push_back(t);
//   for (int j = 0; j < 24; j++) {
//     if (!(j == 0 || j == 4)) {
//       t = vector<int>(24);
//       for (int i = 0; i < 24; i++)
//         t[i] = (i == j) ? -3 : 1;
//       _points.push_back(t);
//     }
//   }
//   for (int j = 0; j < 77; j++) {
//     t = vector<int>(24);
//     for (int i = 0; i < 24; i++)
//       t[i] = ((_octads[j] >> i) & 1) ? 2 : 0;
//     _points.push_back(t);
//   }
//   printPoints();
// }

// void Lattice::fillEdges() {
//   int count = 0;
//   for (int i = 0; i < 100; i++) {
//     for (int j = 0; j < i; j++) {
//       int v = 0;
//       for (int k = 0; k < 24; k++) {
//         v += (_points[i][k] - _points[j][k]) * (_points[i][k] -
//         _points[j][k]);
//       }
//       if (v == 48) {
//         _edges[count] = sf::Vector2f(j, i);
//         count++;
//       }
//     }
//   }
// }