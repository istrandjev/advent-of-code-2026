import re
from z3 import Int, Solver

EXACT_REGEX = '(\w+) is at ([0-9+-]+),([0-9+-]+)'
BETWEEN_REGEX = '(\w+) is between (\w+) and (\w+)'
RELATIVE_REGEX = '(\w+) is ([0-9+-]+),([0-9+-]+) from (\w+)'

def get_variable(var_name: str, variables: dict) -> Int:
    if var_name not in variables:
        variables[var_name] = Int(var_name)
    return variables[var_name]

def get_coordinates(variable_name: str, x_solver: Solver, y_solver: Solver) -> tuple[int, int]:
    x = x_solver.model()[get_variable(variable_name, x_variables)].as_long()
    y = y_solver.model()[get_variable(variable_name, y_variables)].as_long()
    return x // 2, y // 2

if __name__ == "__main__":
    x_variables = {}
    y_variables = {}

    x_solver = Solver()
    y_solver = Solver()
    with open('test7.in') as f:
        for line in f:
            m = re.match(EXACT_REGEX, line)
            if m:
                variable = m[1]
                x, y = int(m[2]) * 2, int(m[3]) * 2

                x_variable = get_variable(variable, x_variables)
                y_variable = get_variable(variable, y_variables)
                
                x_solver.add(x_variable == x)
                y_solver.add(y_variable == y)
            else:
                m = re.match(BETWEEN_REGEX, line)
                if m:
                    x_var = [get_variable(m[i + 1], x_variables) for i in range(3)]
                    y_var = [get_variable(m[i + 1], x_variables) for i in range(3)]
                    x_solver.add(x_var[0] * 2 - x_var[1] - x_var[2] == 0)
                    y_solver.add(y_var[0] * 2 - y_var[1] - y_var[2] == 0)
                else:
                    m = re.match(RELATIVE_REGEX, line)
                    x, y = int(m[2]) * 2, int(m[3]) * 2
                    x_var1 = get_variable(m[1], x_variables)
                    x_var2 = get_variable(m[4], x_variables)
                    y_var1 = get_variable(m[1], x_variables)
                    y_var2 = get_variable(m[4], x_variables)
                    x_solver.add(x_var1 == x_var2 + x)
                    y_solver.add(y_var1 == y_var2 + y)

    x_solver.check()
    y_solver.check()
    x, y = get_coordinates('SHOVEL', x_solver, y_solver)
    print(f'Part 1: {x},{y}')
    x, y = get_coordinates('X', x_solver, y_solver)
    print(f'Part 2: {x},{y}')
