import heapq

# NOTE:
# - Normal Divide : 10/3 = 3.3333333333333335 | 10//3 = 4 - floor division | -10//3 = -4 - as it rounds down not towards zero

# ==== String + Map ====

def character_freq():
  s = input()
  mp = {} # or dict() - same

  for c in s:
    mp[c] = mp.get(c, 0) + 1 

  print(mp)


def minimum_steps_to_make_all_characters_equal():
    s = input()
    mp = {}

    for c in s:
        mp[c] = mp.get(c, 0) + 1

    max_freq = 0

    for key, val in mp.items():
        max_freq = max(max_freq, val)

    ans = len(s) - max_freq
    print(ans)


# ==== Priority Queue (minheap) + How to take different array inputs ====

def min_cost_of_adding_all_the_numbers():

    # Space seperated numbers on one line
    nums = list(map(int, input().split()))

    # Comma seperated numbers in a line
    # nums = list(map(int, input().split(',')))

    # When nuber of rows given and numbers onseperate lines
    # n = int(input())
    # nums = [int(input()) for _ in range(n)]

    if len(nums) < 1:
      return nums[0]

    # Converts the arr into min heap
    heapq.heapify(nums)

    total_cost = 0

    while len(nums) > 1:
        # Pop the two smallest elements (removes them from the heap)
        first = heapq.heappop(nums)
        second = heapq.heappop(nums)

        # Add their sum to total_cost and push it back into the heap
        curr_sum = first + second
        total_cost += curr_sum
        heapq.heappush(nums, curr_sum)

    return total_cost


# def find_longest_common_sub_sequesnce():
#   s1 = input()
#   s2 = input()
  
# ==== How to take decimal inputs | print format | round ====

def fuel_consumption():
    print("Enter the no of liters to fill the tank")
    ltt = int(input())

    if ltt < 1:
        print("{} is an Invalid Input".format(ltt))
        return

    print("Enter the distance covered")
    diss = int(input())

    if diss < 1:
        print("{} is an Invalid Input".format(diss))
        return

    # Liters per 100 KM
    hundred = (ltt / diss) * 100

    print("Liters/100KM")
    print(round(hundred, 2))

    # Miles per gallon
    miles = diss * 0.6214
    gallons = ltt * 0.2642
    mg = miles / gallons

    print("Miles/gallons")
    print(round(mg, 2))


#  How to reverse a number 
def check_palindrome():

  n=input()
  if(int(n)<0):
      print("Invalid Input")

  elif(n==n[::-1]):
      print("Palindrome")

  else:
      print("Not a Palindrome")


# How to iterate a tring 
def iterate_string():
  s = "Hello"

  for c in s:
      print(c)