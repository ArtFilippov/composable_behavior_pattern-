#pragma once
#include "Page.h"

class ScreamingTitleImpl : public Page::TitleImpl {

    std::shared_ptr<TitleImpl> p;

  public:
    ScreamingTitleImpl(const std::shared_ptr<TitleImpl> &p) : p(p) {}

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
    ScreamingTitle(const Page &p)
        : Page(p, [&](std::shared_ptr<TitleImpl> &tit, std::shared_ptr<ContentImpl> &) {
              tit = std::make_shared<ScreamingTitleImpl>(tit);
          }) {}
};
