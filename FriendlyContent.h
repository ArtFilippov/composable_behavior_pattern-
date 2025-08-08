#pragma once
#include "Page.h"

class FriendlyContentImpl : public Page::ContentImpl {

    std::shared_ptr<ContentImpl> p;

  public:
    FriendlyContentImpl(const std::shared_ptr<ContentImpl> &p) : p(p) {}

    std::string content() override {
        std::cout << "FriendlyContentImpl->";
        std::string original = p->content();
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

class FriendlyContent : public Page {

  public:
    FriendlyContent(const Page &p)
        : Page(p, [&](std::shared_ptr<TitleImpl> &, std::shared_ptr<ContentImpl> &cont) {
              cont = std::make_shared<FriendlyContentImpl>(cont);
          }) {}
};
