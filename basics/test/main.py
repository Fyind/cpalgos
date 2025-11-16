import os
from random import *


my = 'm.exe'
std = 'std.exe'



class DSU:
    def __init__(self,n=0) -> None:
        self.fa = [-1]*(n+1)

    def find(self, x: int)->int:
        if self.fa[x] == -1:
            return x
        else:
            self.fa[x] = self.find(self.fa[x])
            return self.fa[x]
    def join(self, x, y):
        fax = self.find(x)
        fay = self.find(y)
        if fax == fay:
            return False 
        else:
            self.fa[fax] = y
            return True

def generateComplete(n):
    all_edges = []
    for i in range(1, n+1):
        for j in range(i+1,n+1):
            all_edges.append((i,j))
    return all_edges

def generateTree(n):
    all_edges = generateComplete(n)
    shuffle(all_edges)
    edges = []
    dsu = DSU(n)
    for (a,b) in all_edges:
        if dsu.join(a,b):
            edges.append((a,b))
    return edges
    
def generate_connected_Graph(n,m):
    all_edges = generateComplete(n)
    edges = []
    dsu = DSU(n)
    for (a,b) in all_edges:
        if len(edges) < n-1:
            if dsu.join(a,b):
                edges.append((a,b))
        elif len(edges) == m:
            break
        else:
            edges.append((a,b))
    return edges

def genTests(i):
    f = open('input.txt', 'w')
    N = randint(5,15)
    edges = generateTree(N)
    f.writelines(str(N))
    f.writelines('\n')
    for (a,b) in edges:
        f.writelines(str(a)+" " + str(b)+"\n")


def duipai():
    for i in range(1010, 1000000):
        genTests(i)
        os.system(std + ' < input.txt > std.out')
        os.system(my + ' < input.txt > my.out')
        if os.system('fc std.out my.out'):
            print("WA")
            exit()

duipai()
print('AC_all')