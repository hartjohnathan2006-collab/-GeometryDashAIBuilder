#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/TextInput.hpp>
#include <algorithm>
#include <cmath>
#include <regex>
#include <random>
#include <cctype>
using namespace geode::prelude;
class $modify(AIEditor, EditorUI) {
    struct Fields {
        TextInput* input = nullptr;
        CCMenu* panel = nullptr;
        std::vector<Ref<GameObject>> last;
    };
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        menu->setPosition({size.width-48, size.height-68});
        auto button = CCMenuItemSpriteExtra::create(ButtonSprite::create("AI Builder", "goldFont.fnt", "GJ_button_01.png", .65f), this, menu_selector(AIEditor::toggleAI));
        menu->addChild(button); addChild(menu, 100);
        auto panel = CCMenu::create(); panel->setPosition({size.width/2,size.height/2+40});
        auto input = TextInput::create(300,"30 seconds, harder, 120 BPM");
        input->setPosition({0,30}); panel->addChild(input);
        m_fields->input=input;
        auto build = CCMenuItemSpriteExtra::create(ButtonSprite::create("Build"),this,menu_selector(AIEditor::generate));
        build->setPosition({-65,-5}); panel->addChild(build);
        auto undo = CCMenuItemSpriteExtra::create(ButtonSprite::create("Undo AI"),this,menu_selector(AIEditor::undoAI));
        undo->setPosition({65,-5}); panel->addChild(undo);
        panel->setVisible(false); addChild(panel,101); m_fields->panel=panel;
        return true;
    }
    void toggleAI(CCObject*) { auto p=m_fields->panel; p->setVisible(!p->isVisible()); }
    void generate(CCObject*) {
        auto prompt=m_fields->input->getString();
        std::transform(prompt.begin(),prompt.end(),prompt.begin(),[](unsigned char c){return std::tolower(c);});
        auto number=[&](const char* pattern,int fallback,int lo,int hi){std::smatch m; if(std::regex_search(prompt,m,std::regex(pattern))) {try{return std::clamp(std::stoi(m[1]),lo,hi);}catch(...){}}return fallback;};
        int seconds=number("([0-9]+)\\s*(?:seconds|second|sec)",20,5,90);
        int bpm=number("([0-9]+)\\s*bpm",120,60,240);
        bool hard=prompt.find("hard")!=std::string::npos || prompt.find("demon")!=std::string::npos;
        bool ship=prompt.find("ship")!=std::string::npos;
        bool platforms=prompt.find("platform")!=std::string::npos;
        bool decorate=prompt.find("decor")!=std::string::npos;
        bool orbs=prompt.find("orb")!=std::string::npos;
        bool pads=prompt.find("pad")!=std::string::npos;
        auto layer=LevelEditorLayer::get(); if(!layer)return;
        float start=300;
        auto objects=layer->m_objects;
        if(objects) for(auto obj: CCArrayExt<GameObject*>(objects)) start=std::max(start,obj->getPositionX()+240.f);
        start=std::ceil(start/30)*30;
        m_fields->last.clear();
        auto place=[&](int id,float x,float y){if(auto o=layer->createObject(id,{x,y},true))m_fields->last.emplace_back(o);};
        std::mt19937 rng(std::random_device{}());
        float spacing=std::max(150.f,std::round( (311.6f*60/bpm*(hard?1:2))/30)*30);
        float end=start+seconds*311.6f;
        for(float x=start;x<end;x+=spacing){
            bool flying=ship && x>start+(end-start)*.65f;
            if(flying) { if(x-spacing<=start+(end-start)*.65f)place(13,x,105); if(rng()%2)place(1,x+90,15); else place(1,x+90,285); continue; }
            int count=hard?1+rng()%2:1;
            if(platforms && rng()%4==0){for(int i=0;i<3;i++)place(1,x+i*30,15); if(orbs)place(36,x+120,90);}
            else {for(int i=0;i<count;i++)place(8,x+i*30,15); if(pads && rng()%4==0)place(35,x-60,15);}
            if(decorate)place(1,x,-45);
        }
        m_fields->panel->setVisible(false);
        FLAlertLayer::create("AI Builder", "Layout generated. Playtest before saving or publishing.", "OK")->show();
    }
    void undoAI(CCObject*) {
        // Use the native editor selection/delete action rather than directly destroying nodes.
        if(m_fields->last.empty()) return;
        auto layer=LevelEditorLayer::get(); if(!layer)return;
        auto objects=CCArray::create();
        for(auto const& obj:m_fields->last) if(layer->m_objects && layer->m_objects->containsObject(obj.data())) objects->addObject(obj.data());
        if(objects->count()) { deselectAll(); selectObjects(objects,false); }
        m_fields->last.clear();
        FLAlertLayer::create("Undo AI", "Generated objects selected. Close this message and use the editor Delete button to remove them.", "OK")->show();
        m_fields->panel->setVisible(false);
    }
};
