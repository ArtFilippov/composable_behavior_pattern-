#pragma once
#include "Page.h"

class FriendlyTitleImpl : public Page::TitleImpl {

    std::shared_ptr<TitleImpl> p;

  public:
    FriendlyTitleImpl(const std::shared_ptr<TitleImpl> &p) : p(p) {}

    std::string title() override {
        std::cout << "FriendlyTitleImpl->";
        std::string original = p->title();
        std::string res = "";

        for (auto c : original) {
            if (c == 'o' || c == 'O') {
                res += "<3";
            } else {
                res += c;
            }
        }

        return res;
    }
};

class FriendlyTitle : public Page {

  public:
    FriendlyTitle(const Page &p)
        : Page(p, [&](std::shared_ptr<TitleImpl> &tit, std::shared_ptr<ContentImpl> &) {
              tit = std::make_shared<FriendlyTitleImpl>(tit);
          }) {}
};
