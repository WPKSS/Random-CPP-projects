#include <iostream>
#define MIN_INT 2<<30

using namespace std;

struct Stack {
	Stack* next = NULL;
	Stack* queue = NULL;
	Stack* back = NULL;
	Stack* levelDown = NULL;
	Stack* beginning = NULL;
	int number = MIN_INT;
	char text[14] = { 'X' };
};

void freeMemory(Stack* postfix)
{
	if (!strcmp(postfix->text, "ERROR"))
	{
		while (postfix != NULL)
		{
			Stack* temp = postfix;
			postfix = postfix->back;
			delete temp;
		}
		delete postfix;
		return;
	}

	postfix = postfix->beginning;

	while (strcmp(postfix->text, "END"))
	{
		Stack* temp = postfix;
		postfix = postfix->next;
		delete temp;
	}
	delete postfix;
}

void printStack(Stack* stack)
{
	do
	{
		if (strcmp(stack->text, "X") && stack->number != MIN_INT)
		{
			cout << stack->text << stack->number << " ";
		}
		else if (strcmp(stack->text, "X"))
		{
			cout << stack->text << " ";
		}
		else
		{
			cout << stack->number << " ";
		}
		stack = stack->back;
	} while (stack != NULL);
	cout << "\n";
}

void calculate(Stack* postfix)
{
	postfix = postfix->beginning;
	Stack* stack = NULL;
	while (strcmp(postfix->text, "END"))
	{
		if (stack == NULL)
		{
			stack = new Stack();
		}
		else
		{
			stack->next = new Stack();
			stack->next->back = stack;
			stack = stack->next;
		}
		if (strcmp(postfix->text, "X"))
		{
			strcpy_s(stack->text, postfix->text);
			if (postfix->number != MIN_INT)
			{
				stack->number = postfix->number;
			}
			printStack(stack);
			if (!strcmp(stack->text, "+"))
			{
				Stack* temp = stack;
				stack = stack->back;
				delete temp;
				temp = stack;
				stack->back->number += stack->number;
				stack = stack->back;
				delete temp;
			}
			else if (!strcmp(stack->text, "-"))
			{
				Stack* temp = stack;
				stack = stack->back;
				delete temp;
				temp = stack;
				stack->back->number -= stack->number;
				stack = stack->back;
				delete temp;
			}
			else if (!strcmp(stack->text, "*"))
			{
				Stack* temp = stack;
				stack = stack->back;
				delete temp;
				temp = stack;
				stack->back->number *= stack->number;
				stack = stack->back;
				delete temp;
			}
			else if (!strcmp(stack->text, "/"))
			{
				if (stack->back->number == 0)
				{
					cout << "ERROR" << "\n";
					strcpy_s(stack->text, "ERROR");
					freeMemory(stack);
					return;
				}
				Stack* temp = stack;
				stack = stack->back;
				delete temp;
				temp = stack;
				stack->back->number /= stack->number;
				stack = stack->back;
				delete temp;
			}
			else if (!strcmp(stack->text, "N"))
			{
				Stack* temp = stack;
				stack = stack->back;
				delete temp;
				stack->number = -stack->number;
			}
			else if (!strcmp(stack->text, "IF"))
			{
				Stack* temp = stack;
				stack = stack->back;
				delete temp;
				temp = stack;
				stack = stack->back;
				if (stack->back->number > 0)
				{
					stack->back->number = stack->number;
				}
				else
				{
					stack->back->number = stack->next->number;
				}
				delete temp;
				temp = stack;
				stack = stack->back;
				delete temp;
			}
			else if (!strcmp(stack->text, "MAX"))
			{
				int max = stack->back->number; int j = stack->number;
				for (int i = 0; i < j; i++)
				{
					Stack* temp = stack;
					stack = stack->back;
					if (stack->number > max)
					{
						max = stack->number;
					}
					delete temp;
				}
				stack->number = max;
			}
			else if (!strcmp(stack->text, "MIN"))
			{
				int min = stack->back->number; int j = stack->number;
				for (int i = 0; i < j; i++)
				{
					Stack* temp = stack;
					stack = stack->back;
					if (stack->number < min)
					{
						min = stack->number;
					}
					delete temp;
				}
				stack->number = min;
			}
		}
		else
		{
			stack->number = postfix->number;
		}
		postfix = postfix->next;
	}
	cout << stack->number << "\n";
	delete stack;
}

void conversion(Stack* stack, Stack** postfix)
{
	do {
		if (!strcmp(stack->text, "OCCUPIED"))
		{
			strcpy_s(stack->text, "DONE");
			stack = stack->queue;
		}
		if (stack->text[0] != 'X')
		{
			if (!strcmp(stack->text, "+") || !strcmp(stack->text, "-"))
			{
				//cout << stack->text << "  ";
				strcpy_s((*postfix)->text, stack->text);
			}
		}
		else
		{
			if (stack->number != MIN_INT)
			{
				//cout << stack->number << "  ";
				(*postfix)->number = stack->number;
			}
		}
		if (stack->next != NULL)
		{
			if (stack != stack->beginning)
			{
				Stack* temp = stack;
				stack = stack->next;
				delete temp;
			}
			else
			{
				stack = stack->next;
			}
			if (strcmp((*postfix)->text, "X") || (*postfix)->number != MIN_INT)
			{
				(*postfix)->next = new Stack();
				(*postfix)->next->back = *postfix;
				(*postfix)->next->beginning = (*postfix)->beginning;
				*postfix = (*postfix)->next;
			}
		}
		else
		{
			if (stack->beginning->text[0] != 'X' && strcmp(stack->beginning->text, "(") && strcmp(stack->beginning->text, "DONE"))
			{
				Stack* temp = stack;
				if (strcmp((*postfix)->text, "X") || (*postfix)->number != MIN_INT)
				{
					(*postfix)->next = new Stack();
					(*postfix)->next->back = *postfix;
					(*postfix)->next->beginning = (*postfix)->beginning;
					*postfix = (*postfix)->next;
				}
				if (stack->beginning->number != MIN_INT)
				{
					//cout << stack->beginning->text << stack->beginning->number << "  ";
					(*postfix)->number = stack->beginning->number;
					strcpy_s((*postfix)->text, stack->beginning->text);
				}
				else
				{
					//cout << stack->beginning->text << "  ";
					strcpy_s((*postfix)->text, stack->beginning->text);
				}
				stack = stack->beginning;
				delete temp;
			}
			if (stack->beginning->levelDown != NULL)
			{
				Stack* temp = stack;
				if (strcmp((*postfix)->text, "X") || (*postfix)->number != MIN_INT)
				{
					(*postfix)->next = new Stack();
					(*postfix)->next->back = *postfix;
					(*postfix)->next->beginning = (*postfix)->beginning;
					*postfix = (*postfix)->next;
				}
				stack = stack->beginning->levelDown;
				delete temp;
			}
			else
			{
				if (strcmp((*postfix)->text, "X") || (*postfix)->number != MIN_INT)
				{
					(*postfix)->next = new Stack();
					(*postfix)->next->back = *postfix;
					(*postfix)->next->beginning = (*postfix)->beginning;
					*postfix = (*postfix)->next;
				}
				delete stack;
				strcpy_s((*postfix)->text, "END");
				break;
			}
		}
	} while (1);
}

Stack** add(Stack** stack, int number, char* text)
{
	while (1)
	{

		if ((*stack)->beginning != NULL)
		{
			if ((*stack)->beginning->levelDown != NULL)
			{
				if (!strcmp((*stack)->beginning->text, "N") && strcmp((*stack)->text, "N") && ((*stack)->number != MIN_INT || strcmp((*stack)->text, "X")))
				{
					*stack = (*stack)->beginning->levelDown;
				}
				else
				{
					if ((*stack)->back != NULL)
					{
						if ((*stack)->beginning->text[0] != (*stack)->back->text[0] && ((*stack)->beginning->text[0] == '*' || (*stack)->beginning->text[0] == '/'))
						{
							*stack = (*stack)->beginning->levelDown;
						}
						else
						{
							break;
						}
					}
					else
					{
						break;
					}
				}
			}
			else
			{
				break;
			}
		}
		else
		{
			cout << "PROBLEM 1 \n";
			break;
		}
	}
	if (text == NULL)
	{
		if ((*stack)->text[0] == 'X' && (*stack)->number == MIN_INT)
		{
			(*stack)->number = number;
			(*stack)->beginning = *stack;
		}
		else if (!strcmp((*stack)->text, "ADD"))
		{
			(*stack)->number = number;
			strcpy_s((*stack)->text, "X");
		}
		else
		{
			(*stack)->next = new Stack();
			(*stack)->next->back = *stack;
			(*stack)->next->beginning = (*stack)->beginning;
			*stack = (*stack)->next;
			(*stack)->number = number;
		}
	}
	else if (number == NULL)
	{
		if (!strcmp(text, ","))
		{
			if (!strcmp((*stack)->beginning->text, "MIN") || !strcmp((*stack)->beginning->text, "MAX"))
			{
				(*stack)->beginning->number++;
			}
			while ((*stack)->next != NULL)
			{
				*stack = (*stack)->next;
			}
			(*stack)->next = new Stack();
			(*stack)->next->back = *stack;
			*stack = (*stack)->next;
			strcpy_s((*stack)->text, "ADD");
			(*stack)->beginning = (*stack)->back->beginning;
			return stack;
		}
		if (!strcmp(text, ")"))
		{
			if ((*stack)->beginning->levelDown != NULL)
			{
				*stack = (*stack)->beginning->levelDown;
				if (!strcmp((*stack)->beginning->text, "N"))
				{
					if ((*stack)->number != MIN_INT || strcmp((*stack)->text, "X"))
					{
						if ((*stack)->beginning->levelDown != NULL)
						{
							*stack = (*stack)->beginning->levelDown;
						}
					}
				}
				return stack;
			}
			else
			{
				return stack;
			}
		}
		if (!strcmp(text, "+") || !strcmp(text, "-"))
		{
			if ((*stack)->next != NULL)
			{
				if (!strcmp((*stack)->next->text, "+") || !strcmp((*stack)->next->text, "-"))
				{
					*stack = (*stack)->next;
				}
			}
			if ((*stack)->next == NULL)
			{
				(*stack)->next = new Stack();
				(*stack)->next->back = *stack;
				*stack = (*stack)->next;
				(*stack)->beginning = (*stack)->back->beginning;
				strcpy_s((*stack)->text, "ADD");
				(*stack)->next = new Stack();
				(*stack)->next->back = *stack;
				(*stack)->next->beginning = (*stack)->beginning;
				strcpy_s((*stack)->next->text, text);
			}
			return stack;
		}
		if (!strcmp(text, "MIN") || !strcmp(text, "MAX") || !strcmp(text, "IF") || !strcmp(text, "(") || !strcmp(text, "N"))
		{
			if (!strcmp(text, "("))
			{
				if (!strcmp((*stack)->text, "MIN") || !strcmp((*stack)->text, "MAX") || !strcmp((*stack)->text, "IF"))
				{
					(*stack)->next = new Stack();
					(*stack)->next->back = *stack;
					*stack = (*stack)->next;
					strcpy_s((*stack)->text, "ADD");
					(*stack)->beginning = (*stack)->back->beginning;
					return stack;
				}
				if (strcmp((*stack)->text, "X") && strcmp((*stack)->text, "ADD") && strcmp((*stack)->text, "N") && strcmp((*stack)->text, "OCCUPIED") && strcmp((*stack)->text, "("))
				{
					return stack;
				}
			}
			if ((strcmp((*stack)->text, "ADD") && (*stack)->next == NULL) || (*stack)->number != MIN_INT)
			{
				(*stack)->next = new Stack();
				(*stack)->next->back = *stack;
				*stack = (*stack)->next;
				(*stack)->beginning = (*stack)->back->beginning;
			}
			strcpy_s((*stack)->text, "OCCUPIED");
			(*stack)->queue = new Stack();
			(*stack)->queue->levelDown = *stack;
			(*stack) = (*stack)->queue;
			(*stack)->beginning = *stack;
			strcpy_s((*stack)->text, text);
			if (!strcmp((*stack)->text, "MIN") || !strcmp((*stack)->text, "MAX"))
			{
				(*stack)->number = 1;
			}
		}
		else if (!strcmp(text, "*") || !strcmp(text, "/"))
		{
			Stack* second = new Stack(); Stack* first = new Stack();

			strcpy_s(second->text, (*stack)->text); second->back = first; second->queue = (*stack)->queue; second->beginning = first; second->number = (*stack)->number;
			if ((*stack)->queue != NULL)
			{
				(*stack)->queue->levelDown = second;
			}
			strcpy_s(first->text, text); first->next = second; first->beginning = first; first->levelDown = *stack;
			strcpy_s((*stack)->text, "OCCUPIED"); (*stack)->queue = first; (*stack)->number = 0;
			*stack = second;
		}
		else
		{
			(*stack)->next = new Stack();
			(*stack)->next->beginning = (*stack)->beginning;
			(*stack)->next->back = *stack;
			*stack = (*stack)->next;
			strcpy_s((*stack)->text, text);
		}
	}
	return stack;
}

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int n;
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		Stack* origin = new Stack();
		Stack* clone = origin;
		Stack* postfix = new Stack();
		postfix->beginning = postfix;
		clone->beginning = clone;
		cin.ignore();
		while (1)
		{
			char input = cin.get();
			if ((input >= '0') && (input <= '9'))
			{
				int number;
				cin.unget();
				cin >> number;
				clone = *add(&clone, number, NULL);
			}
			else
			{
				char xd[14];
				cin.unget();
				cin >> xd;
				if (!strcmp(xd, "."))
				{
					break;
				}
				clone = *add(&clone, NULL, xd);
			}
			cin.ignore();
		}
		cin.ignore();
		conversion(origin, &postfix);
		postfix = postfix->beginning;
		cout << "\n";
		while (strcmp(postfix->text, "END"))
		{
			if (strcmp(postfix->text, "X"))
			{
				if (postfix->number != MIN_INT)
				{
					cout << postfix->text << postfix->number << "  ";
				}
				else
				{
					cout << postfix->text << "  ";
				}
			}
			else
			{
				cout << postfix->number << "  ";
			}
			postfix = postfix->next;
		}
		cout << "\n";
		calculate(postfix);
		freeMemory(postfix);
	}
	return 0;
}