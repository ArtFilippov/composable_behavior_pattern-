#pragma once
#include "Page.h"

class ScreamingContentImpl : public Page::ContentImpl {

    std::shared_ptr<ContentImpl> p;

  public:
    ScreamingContentImpl(std::shared_ptr<ContentImpl> p) : p(p) {}

    std::string content() override {
        std::cout << "ScreamingContentImpl->";
        std::string str = p->content();

        for (auto &c : str) {
            if (c >= 'a' && c <= 'z') {
                c += 'A' - 'a';
            }
        }

        return str;
    }
};

class ScreamingContent : public Page {

  public:
    ScreamingContent(std::shared_ptr<Page> p) {
        Page::contentImpl = std::make_shared<ScreamingContentImpl>(p->contentImpl);
        Page::titleImpl = p->titleImpl;
    }
};
