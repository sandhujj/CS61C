
def fizzbuzz(num):
  if num % 15 == 0: # edit this line
    print(f"{num}: fizzbuzz")
  elif num % 3 == 0: # edit this line
    print(f"{num}: fizz")
  elif num % 5 == 0: 
     print(f"{num}: buzz")

for i in range(1, 20):
  fizzbuzz(i)

# pretend there's code here...
