# TextGenerator

Allows users to input a file name and a value to create an n-gram. Using this n-gram a map is created gathering n-1 words as a 
prefix and adding its following suffix as its value. The user must also enter the number of words they would like to generate. 
A random text is then generated using the map. This will essentially generate text that will more or so sound like the writer 
of the text file provided depending on the n-grams the more n-grams that are used the more likely it will sound like the writer.

1. Prompts user to input a filename, then proceeds to ask for the n-grams, lastly asks the total number of words to generate.
2. The user is then prompted to build, print, generate text, start over, or to exit. User must always choose to build before choosing to generate text or print.
3. The program then proceeds to build the map of words to prefixes.
4. When generating text, the program randomly chooses a word to begin with then proceeds to randomly choose the word's suffix until the n-gram is met and repeats this process until the
   total number of words to be generated is met.

[Short Demo](https://drive.google.com/file/d/15ueMVTftSauXI80NGEhhC_Bq1_SiM-Z2/view?usp=sharing)
