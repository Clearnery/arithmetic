#pragma once
#include "Stack.h"
#include <string>
#include <vector>
#include <sstream>

class TFormula 
{
private:
    std::string infix;    
    std::string postfix;  

    
    bool isOp(char c) //проверка на оператор
    {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '(' || c == ')'; 
    }

    
	int priority(char op) //приоритет оператора
    {
        if (op == '(') return 0;
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return -1;
    }

public:
    
    TFormula(std::string expr = "") : infix(expr), postfix("") 
    {}

    
    std::vector<std::pair<int, int>> checkBrackets() 
    {
        std::vector<std::pair<int, int>> result;
        TStack<int> stack(infix.length());//создаем стек для задачи

        for (int i = 0; i < infix.length(); i++) 
        {
            if (infix[i] == '(') 
            {
                stack.Push(i + 1); // позиции скобок (нумерация с 1)
            }
            else if (infix[i] == ')') 
            {
                if (!stack.IsEmpty()) 
                {
                    int open = stack.Pop();
                    result.push_back({ open, i + 1 }); //записываем пару позиций
                }
                else 
                {
                    result.push_back({ 0, i + 1 });//если закрывающаяся, а стек пуст - ошибка
                }
            }
        }

        
        while (!stack.IsEmpty()) 
        {
            int open = stack.Pop();
            result.push_back({ open, 0 });
        }

        return result;
    }

    
    std::string toPostfix()
    {
        if (!postfix.empty()) return postfix;

        TStack<char> stack(infix.length());
        postfix = "";
        bool lastWasDigit = false;

        
        for (size_t i = 0; i < infix.length(); i++)
        {
            char c = infix[i];

            
            if (isdigit(c) || c == '.')//числа сразу в вывод
            {
                if (lastWasDigit) 
                {
                    postfix += c;              
                }
                else 
                {
                    if (!postfix.empty()) postfix += ' ';
                    postfix += c;              
                }
                lastWasDigit = true;
            }
            // Если оператор
            else if (isOp(c))
            {
                lastWasDigit = false;

                if (c == '(') 
                {
                    stack.Push(c);
                }
                else if (c == ')') 
                {
                    while (!stack.IsEmpty()) //выталкиваем операторы до скобки
                    {
                        char top = stack.Pop();
                        if (top == '(') break;
                        postfix += ' ';
                        postfix += top;
                    }
                }
                else 
                {
                    while (!stack.IsEmpty()) 
                    {
                        char top = stack.Pop();
                        if (top == '(') 
                        {
                            stack.Push(top);  // Возвращаем '(' обратно
                            break;
                        }
                        if (priority(top) < priority(c)) 
                        {
                            stack.Push(top);  
                            break;
                        }
                        postfix += ' ';
                        postfix += top;
                    }
                    stack.Push(c);
                }
            }
            
            else if (isspace(c)) 
            {
                lastWasDigit = false;
            }
        }
        while (!stack.IsEmpty()) 
        {
            postfix += ' ';
            postfix += stack.Pop();
        }

        return postfix;
    }

    double calculate() 
    {
        if (postfix.empty()) toPostfix();

        TStack<double> stack(postfix.length());
        std::stringstream ss(postfix); //для чтения
        std::string token;

        while (ss >> token) 
        {
            //число
            if (isdigit(token[0]) || (token[0] == '.' && token.length() > 1))//или число, или точка, но не с начала(не может быть .5)
            {
                stack.Push(std::stod(token));//пишем double
            }
            //оператор
            else if (isOp(token[0])) 
            {
                double b = stack.Pop();
                double a = stack.Pop();

                switch (token[0]) 
                {
                case '+': stack.Push(a + b); break;//операции(выполнение и запись обратно в стек)
                case '-': stack.Push(a - b); break;
                case '*': stack.Push(a * b); break;
                case '/': stack.Push(a / b); break;
                }
            }
        }

        return stack.Pop();
    }

    
    std::string getInfix() { return infix; }
    std::string getPostfix() { return postfix; }

    
    void setExpression(std::string expr)
    {
        infix = expr;
        postfix = "";
    }
};