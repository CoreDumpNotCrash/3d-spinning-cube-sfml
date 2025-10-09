#include <SFML/Graphics.hpp>
#include "Tools.hpp"
#include <array>

int main()
{
    sf::RenderWindow window(sf::VideoMode({800, 600}), "3D spinning cube", sf::Style::Close);

    window.setFramerateLimit(60);

    std::array<Point3D, 8> vertices = {{
        {-0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f, -0.5f},
        { 0.5f,  0.5f, -0.5f},
        {-0.5f,  0.5f, -0.5f},
        {-0.5f, -0.5f,  0.5f},
        { 0.5f, -0.5f,  0.5f},
        { 0.5f,  0.5f,  0.5f},
        {-0.5f,  0.5f,  0.5f}
    }};

    std::array<std::pair<int,int>, 12> edges = {{
        {0,1}, {1,2}, {2,3}, {3,0},
        {4,5}, {5,6}, {6,7}, {7,4},
        {0,4}, {1,5}, {2,6}, {3,7} 
    }};

    float angleX, angleY, angleZ = 0.f;
    float cube_size = 25.f;
    float distance = 3.f;

    bool dark_theme = true;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        if (dark_theme)
        {
            window.clear(sf::Color::Black);
        }
        else
        {
            window.clear(sf::Color::White);
        }

        Point3D rotated[vertices.size()];
        Point2D projected[vertices.size()];

        for (int i = 0; i < vertices.size(); ++i)
        {
            Point3D point = vertices[i];
            point = rotate_point_x(angleX, point);
            point = rotate_point_y(angleY, point);
            point = rotate_point_z(angleZ, point);
            rotated[i] = point;

            Point2D proj = project_point(distance, rotated[i], cube_size);

            projected[i].x = proj.x * cube_size + window.getSize().x / 2.f;
            projected[i].y = proj.y * cube_size + window.getSize().y / 2.f;
        }

        for (const auto& edge : edges)
        {
            sf::Vertex line[2];
            line[0].position = sf::Vector2f(projected[edge.first].x, projected[edge.first].y);
            line[1].position = sf::Vector2f(projected[edge.second].x, projected[edge.second].y);
            if (dark_theme)
            {
                line[0].color = sf::Color::White;
                line[1].color = sf::Color::White;
            } 
            else
            {
                line[0].color = sf::Color::Black;
                line[1].color = sf::Color::Black;
            }
            window.draw(line, 2, sf::PrimitiveType::Lines);
        }

        angleX += 0.01f;
        angleY += 0.01f;
        angleZ += 0.01f;

        window.display();
    }
}
    