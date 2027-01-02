#include "AlertLayer.hpp"
#include <Geode/ui/Label.hpp>

using namespace ub;
using namespace cocos2d;

bool AlertLayer::init(std::string_view title, std::string_view content, float width, float height) {
    if (!Popup::init(width, height, "square01_001.png")) return false;

    m_title = Label::create(std::string(title), "goldFont.fnt");
    m_title->setID("title");
    m_title->setAnchorPoint({0.5f, 1.f});
    m_title->setPosition({
        m_mainLayer->getContentWidth() / 2.f,
        m_mainLayer->getContentHeight() - 15.f
    });
    m_title->setScale(0.9f);
    m_mainLayer->addChild(m_title);

    if (!content.empty()) {
        m_contentTextArea = Label::create(std::string(content), "chatFont.fnt");
        m_contentTextArea->setID("content-text-area");
        m_contentTextArea->setBreakWords(true);
        m_contentTextArea->setMaxWidth(m_mainLayer->getContentWidth() - 10.f);
        m_contentTextArea->setPosition({m_mainLayer->getContentWidth()/2.f, 5.f + m_mainLayer->getContentHeight()/2.f});
        m_mainLayer->addChild(m_contentTextArea);
    }

    m_mainLayer->removeChild(m_closeBtn); // byee

    m_buttonsContainer = CCNode::create();
    m_buttonsContainer->setID("buttons-container");
    m_buttonsContainer->setContentSize({m_mainLayer->getContentWidth() - 16.f, 30.f});
    m_buttonsContainer->setAnchorPoint({0.5f, 0.5f});
    m_buttonsContainer->setPosition({m_mainLayer->getContentWidth()/2.f, 30.f});
    m_buttonsContainer->setLayout(
        SimpleRowLayout::create()
            ->setMainAxisAlignment(MainAxisAlignment::Even)
            ->setMinRelativeScale(0.85f)
    );
    m_mainLayer->addChild(m_buttonsContainer);

    return true;
}

AlertLayer* AlertLayer::create(std::string_view title, std::string_view content) {
    auto ret = new AlertLayer();
    if (ret->init(title, content, 250.f, 140.f)) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

void AlertLayer::setInternalContentWidth(float width) {
    m_mainLayer->setContentWidth(width);

    m_bgSprite->setContentWidth(width);
    m_bgSprite->setPositionX(width / 2.f);

    if (m_title) {
        m_title->setPositionX(width / 2.f);
    }
    if (m_contentTextArea) {
        m_contentTextArea->setPositionX(width / 2.f);
    }

    m_buttonsContainer->setContentSize({width, 30.f});
    m_buttonsContainer->setPositionX(width / 2.f);
    m_buttonsContainer->updateLayout();
}

void AlertLayer::createNewButton(std::string_view label, Button::ButtonCallback callback/* = nullptr*/, bool closePopup/* = true*/) {
    NineSlice* bg = NineSlice::create("GJ_button_01.png");
    bg->setContentHeight(30.f);
    Label* labelNode = Label::create(std::string(label), "goldFont.fnt");
    labelNode->setAlignment(geode::Label::Alignment::Center);
    labelNode->setLineSpacing(4.f);
    bg->addChild(labelNode);
    bg->setContentWidth(labelNode->getContentWidth()+16.f);

    labelNode->setPosition(bg->getContentSize() / 2.f);

    Button* btn = Button::createWithNode(bg, [this, closePopup, callback = std::move(callback)](Button* sender) mutable {
        if (callback != nullptr)
            callback(sender);
        if (closePopup) {
            onClose(sender);
        }
    });
    m_buttonsContainer->addChild(btn);
    m_buttonsContainer->updateLayout();
}
