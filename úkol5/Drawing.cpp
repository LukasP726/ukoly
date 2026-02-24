#include "Drawing.h"
#include <fstream>
#include <iostream>

void SVGDrawing::Init(int width, int height)
{
    m_width = width;
    m_height = height;
    m_svgContent.clear();

    // Začátek SVG dokumentu
    m_svgContent += "<svg viewBox=\"0 0 " + std::to_string(width) + " " + std::to_string(height) +
                    "\" xmlns=\"http://www.w3.org/2000/svg\">\n";
}

void SVGDrawing::Draw_Line(int fromX, int fromY, int toX, int toY, Color clr)
{
    std::string colorName;

    switch (clr)
    {
        case Color::Black:  colorName = "black";  break;
        case Color::Blue:   colorName = "blue";   break;
        case Color::Green:  colorName = "green";  break;
        case Color::Yellow: colorName = "yellow"; break;
        case Color::Red:    colorName = "red";    break;
        default:            colorName = "black";  break;
    }

    m_svgContent += "    <line x1=\"" + std::to_string(fromX) +
                    "\" y1=\"" + std::to_string(fromY) +
                    "\" x2=\"" + std::to_string(toX) +
                    "\" y2=\"" + std::to_string(toY) +
                    "\" stroke=\"" + colorName + "\" />\n";
}

void SVGDrawing::Save_To_File(const std::string& fileBaseName)
{
    // Uzavření SVG dokumentu
    m_svgContent += "</svg>\n";

    std::string fileName = fileBaseName + ".svg";
    std::ofstream fout(fileName);
    if (!fout.is_open())
    {
        std::cerr << "Soubor není otevřen pro zapis: " << fileName << std::endl;
        return;
    }

    fout << m_svgContent;
    fout.close();

    std::cout << "SVG ulozeno jako: " << fileName << std::endl;
}


/******************************************** PPM *************************************************/

/*

Priklad PPM:

P6
100 100
255
<pole bajtu>



pole bajtu je posloupnost binarnich R, G a B slozek za sebou, pixely jdou zleva doprava, shora dolu

*/

void PPMDrawing::Init(int width, int height)
{
    //
}

void PPMDrawing::Draw_Line(int fromX, int fromY, int toX, int toY, Color clr)
{
    //
}

void PPMDrawing::Save_To_File(const std::string& fileBaseName)
{
    //
}
