def character_freq():
  s = input()
  mp = {} # or dict() - same

  for c in s:
    mp[c] = mp.get(c, 0) + 1 

  print(mp)

# character_freq()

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

# minimum_steps_to_make_all_characters_equal()

def find_longest_common_sub_sequesnce():
  s1 = input()
  s2 = input()

  

