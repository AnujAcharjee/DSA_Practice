# ==== How to define an array of size 10 with 0 in all
def rearrage_to_smallest_possible_num():
  num = int(input())

  if num == 0:
    print(0)
    return
  
  is_negative = num < 0
  num = abs(num)

  digits = [0] * 10  
  while num > 0:
    digits[num % 10] += 1
    num //= 10

  ans = 0

  if is_negative:
    # For negative numbers, build the largest possible number (9 down to 0)
    for i in range(9, -1, -1):
      while digits[i] != 0:
        ans = ans * 10 + i
        digits[i] -= 1

    ans = -ans
  else:
    # For positive numbers: smallest non-zero digit first
    for i in range(1, 10):
      if digits[i] != 0:
        ans = i
        digits[i] -= 1
        break

    # Add all zeros
    while digits[0] != 0:
      ans *= 10
      digits[0] -= 1

    # Add remaining digits in ascending order
    for i in range(1, 10):
      while digits[i] != 0:
        ans = ans * 10 + i
        digits[i] -= 1

  print(ans)

# Use ord() to convert each character to its ASCII integer value first
# for ord(c) - ord('a')
def lengthOfLongestSubstring_withOutRepeatingChars():
    s = input()
    n = len(s)

    if n <= 1:
        return n

    chars = [-1] * 128
    maxLen = 0
    i = 0

    for j in range(n):
        ci = ord(s[j])

        # If we've seen this char inside the current window, move left pointer past it
        if chars[ci] >= i:
            i = chars[ci] + 1

        chars[ci] = j
        maxLen = max(maxLen, j - i + 1)

    return maxLen

# === Find the longest palindromic substring in a given string ===
# Approach: Expand Around Center (let each char be a center)
# For each index in the string, expand outward to find both:
#   - Odd-length palindromes (centered at a single character: i, i)
#   - Even-length palindromes (centered between two characters: i, i + 1)
# Track and return the longest palindrome found.

def getPalindrome(s:str, l: int, r: int) -> str:
  while l >= 0 and r < len(s) and s[l] == s[r]:
    l -= 1
    r += 1

  return s[l + 1 : r]

def longest_palindrome_substring(s: str) -> str:
  if len(s) <= 1: 
    return s
  
  maxStr = ""

  for i in range(len(s)):
    oddPalindrome = getPalindrome(s, i, i)
    evenPalindrome = getPalindrome(s, i, i+1)

    if len(oddPalindrome) > len(maxStr):
      maxStr = oddPalindrome

    if len(evenPalindrome) > len(maxStr):
      maxStr = evenPalindrome

  return maxStr

# print(longest_palindrome_substring("ababacd"))
