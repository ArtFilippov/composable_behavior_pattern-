#pragma once
#include "Page.h"

class JustContentImpl : public Page::ContentImpl {

    std::string c;

  public:
    JustContentImpl(std::string c) : c(c) {}

    std::string content() override {
        std::cout << "JustContentImpl";
        return c;
    }
};

class JustTitleImpl : public Page::TitleImpl {

    std::string t;

  public:
    JustTitleImpl(std::string t) : t(t) {}

    std::string title() override {
        std::cout << "JustTitleImpl";
        return t;
    }
};

class JustPage : public Page {

  public:
    JustPage(std::string title, std::string content) {
        Page::titleImpl = std::make_shared<JustTitleImpl>(title);
        Page::contentImpl = std::make_shared<JustContentImpl>(content);
    }
};
