#pragma once

#include "core/config.h"

using namespace tinyxml2;

struct Map
{
    SDL_Renderer *renderer = nullptr;
    tinyxml2::XMLDocument doc;
    XMLElement *mapElement;
    fs::path mapPath;
    struct Object;
    using Property = std::variant<string, int, bool, float, SDL_Color, Object>;
    struct Layer
    {
        int width, height;
        string num, csvText;
        bool visible;
        vector<int> gids;
        XMLElement *dataElement;
    };
    struct Object
    {
        int id;
        string name;
        float x, y, width, height;
        map<string, Property> properties;
    };
    struct Tileset
    {
        int firstGID, columns, rows;
        Image *image;
    } tileset;
    struct ObjectGroup
    {
        map<int, Object> objects;
        Property getProp(int objID, string propName);
    } objectGroup;
    vector<Layer> layers;
    string directory = "maps/", source = "";
    int width, height, tileWidth, tileHeight, pixelWidth, pixelHeight, x, y;
    Map(SDL_Renderer *renderer, string source, int x = 0, int y = 0);
    void render(Vector2D Camera);
    ~Map();

private:
    void loadChildren();
    void loadLayer(XMLElement *child);
    void loadTileset(XMLElement *child);
    void loadObjectGroup(XMLElement *child);
    void loadGroups(XMLElement *child);
    void loadProperty(Object *obj, string name, string type, string value);
};