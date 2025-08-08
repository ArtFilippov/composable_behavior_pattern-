#pragma once
#include "Page.h"

class FriendlyContentImpl : public Page::ContentImpl {

    std::shared_ptr<ContentImpl> p;

  public:
    FriendlyContentImpl(std::shared_ptr<ContentImpl> p) : p(p) {}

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
    FriendlyContent(std::shared_ptr<Page> p) {
        Page::contentImpl = std::make_shared<FriendlyContentImpl>(p->contentImpl);
        Page::titleImpl = p->titleImpl;
    }
};
