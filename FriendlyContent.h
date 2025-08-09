#pragma once
#include "Page.h"

class FriendlyContentImpl : public Page::ContentImpl {
  public:
    FriendlyContentImpl(const ContentImpl *p) : ContentImpl(p) {}

    ~FriendlyContentImpl() {
        std::cout << __PRETTY_FUNCTION__ << std::endl;
        delete ContentImpl::p;
    }

    std::string content() const override {
        std::cout << "FriendlyContentImpl->";
        std::string original = ContentImpl::p->content();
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

    void copyContent(Page::Impl &i) const override {
        std::cout << __PRETTY_FUNCTION__ << "->" << std::endl;
        ContentImpl::p->copyContent(i);
        i.content = new FriendlyContentImpl(i.content);
    };
};

class FriendlyContent : public Page {

  public:
    FriendlyContent(Page &&p)
        : Page(std::move(p), [&](Impl &impl) { impl.content = new FriendlyContentImpl(impl.content); }) {}
};
