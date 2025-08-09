#pragma once
#include "Page.h"

class ScreamingContentImpl : public Page::ContentImpl {

  public:
    ScreamingContentImpl(const ContentImpl *p) : ContentImpl(p) {}

    ~ScreamingContentImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete ContentImpl::p;
    }

    std::string content() const override {
        std::cout << "ScreamingContentImpl->";
        std::string str = ContentImpl::p->content();

        for (auto &c : str) {
            if (c >= 'a' && c <= 'z') {
                c += 'A' - 'a';
            }
        }

        return str;
    }

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        ContentImpl::p->copyContent(i);
        i.content = new ScreamingContentImpl(i.content);
    };
};

class ScreamingContent : public Page {

  public:
    ScreamingContent(Page &&p)
        : Page(std::move(p), [&](Impl &impl) { impl.content = new ScreamingContentImpl(impl.content); }) {}
};
