#include "Stack.h"
#include "formula.h"
#include <gtest.h>


TEST(CheckBracketsTest, CorrectBrackets) 
{
    TFormula formula("(2+3)*4");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 1);
    EXPECT_EQ(brackets[0].first, 1);
    EXPECT_EQ(brackets[0].second, 5);
}

TEST(CheckBracketsTest, NestedBrackets) 
{
    TFormula formula("((1+2)*(3-4))");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 3); 
}

TEST(CheckBracketsTest, ExtraClosingBracket) 
{
    TFormula formula("2+3)");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 1);
    EXPECT_EQ(brackets[0].first, 0); 
    EXPECT_EQ(brackets[0].second, 4); 
}

TEST(CheckBracketsTest, ExtraOpeningBracket) 
{
    TFormula formula("(2+3");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 1);
    EXPECT_EQ(brackets[0].first, 1); 
    EXPECT_EQ(brackets[0].second, 0); 
}

TEST(CheckBracketsTest, MultipleBracketPairs) 
{
    TFormula formula("(a+b)*(c-d)");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 2);
    EXPECT_EQ(brackets[0].first, 1);
    EXPECT_EQ(brackets[0].second, 5);
    EXPECT_EQ(brackets[1].first, 7);
    EXPECT_EQ(brackets[1].second, 11);
}

TEST(CheckBracketsTest, EmptyString) 
{
    TFormula formula("");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 0);
}

TEST(CheckBracketsTest, NoBrackets) 
{
    TFormula formula("2+3*4");
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 0);
}

// Тесты для перевода в постфиксную форму
TEST(ToPostfixTest, SimpleAddition) 
{
    TFormula formula("2+3");
    EXPECT_EQ(formula.toPostfix(), "2 3 +");
}

TEST(ToPostfixTest, WithMultiplication) 
{
    TFormula formula("2+3*4");
    EXPECT_EQ(formula.toPostfix(), "2 3 4 * +");
}

TEST(ToPostfixTest, WithBrackets) 
{
    TFormula formula("(2+3)*4");
    EXPECT_EQ(formula.toPostfix(), "2 3 + 4 *");
}

TEST(ToPostfixTest, ComplexExpression) 
{
    TFormula formula("(5+6*2)-(12-4/5)");
    EXPECT_EQ(formula.toPostfix(), "5 6 2 * + 12 4 5 / - -");
}

TEST(ToPostfixTest, MultipleOperations) 
{
    TFormula formula("3+4*2/(1-5)");
    EXPECT_EQ(formula.toPostfix(), "3 4 2 * 1 5 - / +");
}

TEST(ToPostfixTest, DecimalNumbers) 
{
    TFormula formula("3.5+2.1");
    EXPECT_EQ(formula.toPostfix(), "3.5 2.1 +");
}

TEST(ToPostfixTest, SpacesInExpression) 
{
    TFormula formula("  (  2  +  3  )  *  4  ");
    EXPECT_EQ(formula.toPostfix(), "2 3 + 4 *");
}

TEST(ToPostfixTest, SingleNumber) 
{
    TFormula formula("42");
    EXPECT_EQ(formula.toPostfix(), "42");
}

TEST(ToPostfixTest, RepeatedConversion) 
{
    TFormula formula("2+3");
    std::string postfix1 = formula.toPostfix();
    std::string postfix2 = formula.toPostfix(); 
    EXPECT_EQ(postfix1, postfix2);
    EXPECT_EQ(postfix1, "2 3 +");
}

// Тесты для вычислений
TEST(CalculateTest, SimpleAddition) 
{
    TFormula formula("2+3");
    EXPECT_DOUBLE_EQ(formula.calculate(), 5.0);
}

TEST(CalculateTest, MultiplicationBeforeAddition) 
{
    TFormula formula("2+3*4");
    EXPECT_DOUBLE_EQ(formula.calculate(), 14.0);
}

TEST(CalculateTest, WithBrackets) 
{
    TFormula formula("(2+3)*4");
    EXPECT_DOUBLE_EQ(formula.calculate(), 20.0);
}

TEST(CalculateTest, Division) 
{
    TFormula formula("10/2");
    EXPECT_DOUBLE_EQ(formula.calculate(), 5.0);
}

TEST(CalculateTest, ComplexExpression) 
{
    TFormula formula("(5+6*2)-(12-4/5)");
    EXPECT_NEAR(formula.calculate(), 5.8, 1e-10);
}

TEST(CalculateTest, DecimalNumbers) 
{
    TFormula formula("3.5+2.1");
    EXPECT_NEAR(formula.calculate(), 5.6, 1e-10);
}

TEST(CalculateTest, MultipleOperations) 
{
    TFormula formula("3+4*2/(1-5)");
    EXPECT_NEAR(formula.calculate(), 1.0, 1e-10);
}

TEST(CalculateTest, ChainedOperations) 
{
    TFormula formula("10-3-2");
    EXPECT_DOUBLE_EQ(formula.calculate(), 5.0);
}

TEST(CalculateTest, MultiplicationChain) 
{
    TFormula formula("2*3*4");
    EXPECT_DOUBLE_EQ(formula.calculate(), 24.0);
}

TEST(CalculateTest, DivisionPrecision) 
{
    TFormula formula("1/3");
    EXPECT_NEAR(formula.calculate(), 0.3333333333333333, 1e-10);
}

TEST(CalculateTest, NegativeResult) 
{
    TFormula formula("2-5");
    EXPECT_DOUBLE_EQ(formula.calculate(), -3.0);
}



TEST(SetExpressionTest, ChangeExpression) 
{
    TFormula formula("2+3");
    EXPECT_EQ(formula.getPostfix(), ""); 

    formula.toPostfix();
    EXPECT_EQ(formula.getPostfix(), "2 3 +");

    formula.setExpression("4*5");
    EXPECT_EQ(formula.getPostfix(), ""); // Сбросилось после setExpression

    formula.toPostfix();
    EXPECT_EQ(formula.getPostfix(), "4 5 *");
}

TEST(SetExpressionTest, CalculateAfterSet) 
{
    TFormula formula("2+3");
    formula.calculate(); // Вычислили первое выражение

    formula.setExpression("4*5");
    EXPECT_DOUBLE_EQ(formula.calculate(), 20.0); // Вычисляем новое выражение
}


TEST(GettersTest, GetInfix) 
{
    TFormula formula("(2+3)*4");
    EXPECT_EQ(formula.getInfix(), "(2+3)*4");
}

TEST(GettersTest, GetPostfixAfterCalculation) 
{
    TFormula formula("2+3");
    EXPECT_EQ(formula.getPostfix(), ""); 

    formula.calculate();
    EXPECT_EQ(formula.getPostfix(), "2 3 +");
}

// Тесты для граничных случаев
TEST(EdgeCasesTest, VeryLongExpression) 
{
    TFormula formula("1+2+3+4+5+6+7+8+9+10");
    EXPECT_NO_THROW(formula.calculate());
    EXPECT_NEAR(formula.calculate(), 55.0, 1e-10);
}

TEST(EdgeCasesTest, ExpressionWithSpacesOnly) 
{
    TFormula formula("   ");
    EXPECT_THROW(formula.calculate(), std::exception);
}

TEST(EdgeCasesTest, SingleOperator) 
{
    TFormula formula("+");
    EXPECT_THROW(formula.calculate(), std::exception);
}

TEST(EdgeCasesTest, OperatorWithoutNumbers) 
{
    TFormula formula("()");
    EXPECT_THROW(formula.calculate(), std::exception);
}


TEST(IntegrationTest, FullPipeline) 
{
    TFormula formula("(3+4)*2-5/2");

    // 1. Проверяем скобки
    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 1);
    EXPECT_EQ(brackets[0].first, 1);
    EXPECT_EQ(brackets[0].second, 5);

    // 2. Переводим в постфиксную
    std::string postfix = formula.toPostfix();
    EXPECT_EQ(postfix, "3 4 + 2 * 5 2 / -");

    // 3. Вычисляем
    double result = formula.calculate();
    EXPECT_NEAR(result, 11.5, 1e-10);

    // 4. Проверяем геттеры
    EXPECT_EQ(formula.getInfix(), "(3+4)*2-5/2");
    EXPECT_EQ(formula.getPostfix(), "3 4 + 2 * 5 2 / -");
}

TEST(IntegrationTest, MultipleOperationsWithDecimals) 
{
    TFormula formula("3.14*2.71+1.41/2.0");

    auto brackets = formula.checkBrackets();
    EXPECT_EQ(brackets.size(), 0); // Нет скобок

    std::string postfix = formula.toPostfix();

    double result = formula.calculate();
    double expected = 3.14 * 2.71 + 1.41 / 2.0;
    EXPECT_NEAR(result, expected, 1e-10);
}


TEST(PerformanceTest, MultipleExpressions) 
{
    TFormula formula;

    formula.setExpression("1+2");
    EXPECT_DOUBLE_EQ(formula.calculate(), 3.0);

    formula.setExpression("3*4");
    EXPECT_DOUBLE_EQ(formula.calculate(), 12.0);

    formula.setExpression("(5+6)*7");
    EXPECT_DOUBLE_EQ(formula.calculate(), 77.0);

    formula.setExpression("8/2");
    EXPECT_DOUBLE_EQ(formula.calculate(), 4.0);
}
