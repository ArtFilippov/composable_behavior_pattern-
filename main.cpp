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
    auto page = ScreamingContent(
        ScreamingTitle(
            FriendlyTitle(
                FriendlyContent(
                    NoLetter(
                        'l',
                        JustPage(
                            "Hello",
                            "World"
                        )
                    )
                ) 
            )
        )
    );
    // clang-format on

    auto title = page.title();
    std::cout << " | title = " << title << std::endl;
    auto content = page.content();
    std::cout << " | content = " << content << std::endl;
    page.rename("Helooooooooooo");
    auto title2 = page.title();
    std::cout << " | title = " << title2 << std::endl;
}
