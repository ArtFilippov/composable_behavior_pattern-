#include "Page.h"
#include "FriendlyTitle.h"
#include "FriendlyContent.h"
#include "ScreamingTitle.h"
#include "ScreamingContent.h"
#include "NoLetter.h"
#include "JustPage.h"

#define snew std::make_shared

int main() {
    // clang-format off
    auto page = snew<ScreamingContent>(
        snew<ScreamingTitle>(
            snew<FriendlyTitle>(
                snew<FriendlyContent>(
                    snew<NoLetter>(
                        'l',
                        snew<JustPage>(
                            "Hello",
                            "World"
                        )
                    )
                ) 
            )
        )
    );
    // clang-format on

    auto title = page->title();
    std::cout << " | title = " << title << std::endl;
    auto content = page->content();
    std::cout << " | content = " << content << std::endl;
}
