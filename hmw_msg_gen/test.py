import os
def remove_trailing_slash(input_string):
    while input_string.endswith('/') or input_string.endswith('\\'):
        input_string = input_string[:-1]
    return input_string

if __name__ == '__main__':
    print(remove_trailing_slash("../mj/"))
    print(remove_trailing_slash("../mj"))
    print(remove_trailing_slash("../mj123/2334"))
    print(remove_trailing_slash("../mj123/2334/"))