#include "Parser.h"

static int passed = 0;
static int failed = 0;

static void test(std::string source, std::string expected) {
    Lexer lexer(source);
    BantamParser parser(lexer);
    auto expr = parser.parseExpression();
    std::stringstream ss;
    expr->print(ss);
    std::string result = ss.str();
    if (result == expected) {
        passed++;
    } else {
        failed++;
        fprintf(stderr, "[FAIL] Expected: %s\n", expected.c_str());
        fprintf(stderr, "         Actual: %s\n", result.c_str());
    }
}

int main(int argc, const char** argv) {
    // Function call.
    test("a()", "a()");
    test("a(b)", "a(b)");
    test("a(b, c)", "a(b, c)");
    test("a(b)(c)", "a(b)(c)");
    test("a(b) + c(d)", "(a(b) + c(d))");
    test("a(b ? c : d, e + f)", "a((b ? c : d), (e + f))");

    // Unary precedence.
    test("~!-+a", "(~(!(-(+a))))");
    test("a!!!", "(((a!)!)!)");

    // Unary and binary predecence.
    test("-a * b", "((-a) * b)");
    test("!a + b", "((!a) + b)");
    test("~a ^ b", "((~a) ^ b)");
    test("-a!", "(-(a!))");
    test("!a!", "(!(a!))");

    // Binary precedence.
    test("a = b + c * d ^ e - f / g", "(a = ((b + (c * (d ^ e))) - (f / g)))");

    // Binary associativity.
    test("a = b = c", "(a = (b = c))");
    test("a + b - c", "((a + b) - c)");
    test("a * b / c", "((a * b) / c)");
    test("a ^ b ^ c", "(a ^ (b ^ c))");

    // Conditional operator.
    test("a ? b : c ? d : e", "(a ? b : (c ? d : e))");
    test("a ? b ? c : d : e", "(a ? (b ? c : d) : e)");
    test("a + b ? c * d : e / f", "((a + b) ? (c * d) : (e / f))");

    // Grouping.
    test("a + (b + c) + d", "((a + (b + c)) + d)");
    test("a ^ (b + c)", "(a ^ (b + c))");
    test("(!a)!", "((!a)!)");

    // Show the results.
    if (failed == 0) {
        printf("Passed all %d tests.\n", passed);
    } else {
        printf("----");
        printf("Failed %d out of %d tests.\n", failed, passed + failed);
    }

    return 0;
}
