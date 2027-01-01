#include <stdio.h>

// #include <core/memory/arena.h>
#include <core/functional/monads/result.h>
#include <core/functional/monads/variant.h>
#include <core/platform.h>
#include <core/string/string_view.h>

#include <stdlib.h>

int main()
{
    // auto arena = shd::Arena::CreateFromLibC(1024);
    // free(arena.value().base);

    shd::Variant<int, const char*> var("tests");

    printf("Hello world %s\n", var.B());
    return 0;
}
