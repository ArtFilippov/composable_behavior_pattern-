#pragma once
#include "Page.h"

class ScreamingTitleImpl : public Page::TitleImpl {

    std::shared_ptr<TitleImpl> p;

  public:
    ScreamingTitleImpl(std::shared_ptr<TitleImpl> p) : p(p) {}

    std::string title() override {
        std::cout << "ScreamingTitleImpl->";
        std::string str = p->title();

        for (auto &c : str) {
            if (c >= 'a' && c <= 'z') {
                c += 'A' - 'a';
            }
        }

        return str;
    }
};

class ScreamingTitle : public Page {

  public:
    ScreamingTitle(std::shared_ptr<Page> p) {
        Page::contentImpl = p->contentImpl;
        Page::titleImpl = std::make_shared<ScreamingTitleImpl>(p->titleImpl);
    }
};
