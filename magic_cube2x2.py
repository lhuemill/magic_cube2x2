#! /usr/bin/env python3

"""Library of Magic Cube 2x2 (2 by 2) routines.

Copyright 2019 Louis Huemiller

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
"""

from __future__ import print_function

import copy

faces = {'L': 'Left',
    'R': 'Right',
    'U': 'Up',
    'D': 'Down',
    'F': 'Front',
    'B': 'Back'}

colors = {'G': 'Green',
    'B': 'Blue',
    'Y': 'Yellow',
    'W': 'White',
    'O': 'Orange',
    'R': 'Red'}

class PosStrOffset:
    LUB = 0
    LUF = 1
    LDB = 2
    LDF = 3
    DASH1 = 4
    RUB = 5
    RUF = 6
    RDB = 7
    RDF = 8
    DASH2 = 9
    UBL = 10
    UBR = 11
    UFL = 12
    UFR = 13
    DASH3 = 14
    DBL = 15
    DBR = 16
    DFL = 17
    DFR = 18
    DASH4 = 19
    FUL = 20
    FUR = 21
    FDL = 22
    FDR = 23
    DASH5 = 24
    BUL = 25
    BUR = 26
    BDL = 27
    BDR = 28

# Solved condition of cube using standard coloring,
# with colors of faces as follows:
#   Left:  Blue
#   Right: Green
#   Up:    Yellow
#   Down:  White
#   Front: Red
#   Back:  Orange
solved = 'BBBB-GGGG-YYYY-WWWW-RRRR-OOOO'

class MagicCube2x2:
    def __init__(self, pos = solved):
        if len(pos) != len(solved):
            raise ValueError('Unexpected pos length of: %u, expected: %u'
                % (len(pos), len(solved)))

        self.state = {}
        self.state['lub'] = pos[PosStrOffset.LUB]
        self.state['luf'] = pos[PosStrOffset.LUF]
        self.state['ldb'] = pos[PosStrOffset.LDB]
        self.state['ldf'] = pos[PosStrOffset.LDF]
        self.state['rub'] = pos[PosStrOffset.RUB]
        self.state['ruf'] = pos[PosStrOffset.RUF]
        self.state['rdb'] = pos[PosStrOffset.RDB]
        self.state['rdf'] = pos[PosStrOffset.RDF]
        self.state['ubl'] = pos[PosStrOffset.UBL]
        self.state['ubr'] = pos[PosStrOffset.UBR]
        self.state['ufl'] = pos[PosStrOffset.UFL]
        self.state['ufr'] = pos[PosStrOffset.UFR]
        self.state['dbl'] = pos[PosStrOffset.DBL]
        self.state['dbr'] = pos[PosStrOffset.DBR]
        self.state['dfl'] = pos[PosStrOffset.DFL]
        self.state['dfr'] = pos[PosStrOffset.DFR]
        self.state['ful'] = pos[PosStrOffset.FUL]
        self.state['fur'] = pos[PosStrOffset.FUR]
        self.state['fdl'] = pos[PosStrOffset.FDL]
        self.state['fdr'] = pos[PosStrOffset.FDR]
        self.state['bul'] = pos[PosStrOffset.BUL]
        self.state['bur'] = pos[PosStrOffset.BUR]
        self.state['bdl'] = pos[PosStrOffset.BDL]
        self.state['bdr'] = pos[PosStrOffset.BDR]

    def rotate(self, face):
        orig = copy.copy(self.state)
        if face == 'L':
            self.state['lub'] = orig['ldb']
            self.state['luf'] = orig['lub']
            self.state['ldb'] = orig['ldf']
            self.state['ldf'] = orig['luf']
            self.state['ubl'] = orig['bdl']
            self.state['ufl'] = orig['bul']
            self.state['dbl'] = orig['fdl']
            self.state['dfl'] = orig['ful']
            self.state['ful'] = orig['ubl']
            self.state['fdl'] = orig['ufl']
            self.state['bul'] = orig['dbl']
            self.state['bdl'] = orig['dfl']
        elif face == 'R':
            self.state['rub'] = orig['ruf']
            self.state['ruf'] = orig['rdf']
            self.state['rdb'] = orig['rub']
            self.state['rdf'] = orig['rdb']
            self.state['ubr'] = orig['fur']
            self.state['ufr'] = orig['fdr']
            self.state['dbr'] = orig['bur']
            self.state['dfr'] = orig['bdr']
            self.state['fur'] = orig['dfr']
            self.state['fdr'] = orig['dbr']
            self.state['bur'] = orig['ufr']
            self.state['bdr'] = orig['ubr']
        elif face == 'U':
            self.state['ubl'] = orig['ufl']
            self.state['ubr'] = orig['ubl']
            self.state['ufl'] = orig['ufr']
            self.state['ufr'] = orig['ubr']
            self.state['lub'] = orig['ful']
            self.state['luf'] = orig['fur']
            self.state['rub'] = orig['bul']
            self.state['ruf'] = orig['bur']
            self.state['ful'] = orig['ruf']
            self.state['fur'] = orig['rub']
            self.state['bul'] = orig['luf']
            self.state['bur'] = orig['lub']
        elif face == 'D':
            self.state['dbl'] = orig['dbr']
            self.state['dbr'] = orig['dfr']
            self.state['dfl'] = orig['dbl']
            self.state['dfr'] = orig['dfl']
            self.state['ldb'] = orig['bdr']
            self.state['ldf'] = orig['bdl']
            self.state['rdb'] = orig['fdr']
            self.state['rdf'] = orig['fdl']
            self.state['fdl'] = orig['ldb']
            self.state['fdr'] = orig['ldf']
            self.state['bdl'] = orig['rdb']
            self.state['bdr'] = orig['rdf']
        elif face == 'F':
            self.state['ful'] = orig['fdl']
            self.state['fur'] = orig['ful']
            self.state['fdl'] = orig['fdr']
            self.state['fdr'] = orig['fur']
            self.state['luf'] = orig['dfl']
            self.state['ldf'] = orig['dfr']
            self.state['ruf'] = orig['ufl']
            self.state['rdf'] = orig['ufr']
            self.state['ufl'] = orig['ldf']
            self.state['ufr'] = orig['luf']
            self.state['dfl'] = orig['rdf']
            self.state['dfr'] = orig['ruf']
        elif face == 'B':
            self.state['bul'] = orig['bur']
            self.state['bur'] = orig['bdr']
            self.state['bdl'] = orig['bul']
            self.state['bdr'] = orig['bdl']
            self.state['lub'] = orig['ubr']
            self.state['ldb'] = orig['ubl']
            self.state['rub'] = orig['dbr']
            self.state['rdb'] = orig['dbl']
            self.state['ubl'] = orig['rub']
            self.state['ubr'] = orig['rdb']
            self.state['dbl'] = orig['lub']
            self.state['dbr'] = orig['ldb']
        else:
            raise ValueError('Unexpected face value of: %s' % face)

    def __str__(self):
        result = '%c%c%c%c' % (
        self.state['lub'],
        self.state['luf'],
        self.state['ldb'],
        self.state['ldf'])

        result += '-%c%c%c%c' % (
        self.state['rub'],
        self.state['ruf'],
        self.state['rdb'],
        self.state['rdf'])

        result += '-%c%c%c%c' % (
        self.state['ubl'],
        self.state['ubr'],
        self.state['ufl'],
        self.state['ufr'])

        result += '-%c%c%c%c' % (
        self.state['dbl'],
        self.state['dbr'],
        self.state['dfl'],
        self.state['dfr'])

        result += '-%c%c%c%c' % (
        self.state['ful'],
        self.state['fur'],
        self.state['fdl'],
        self.state['fdr'])

        result += '-%c%c%c%c' % (
        self.state['bul'],
        self.state['bur'],
        self.state['bdl'],
        self.state['bdr'])

        return result

    def __expr__(self):
        result = '\''
        result += self.__str__()
        result += '\''

        return result

    def displayStr(self):
        result = '  %c%c\n' % (self.state['ubl'], self.state['ubr'])
        result += '  %c%c\n' % (self.state['ufl'], self.state['ufr'])
        result += '%c%c%c%c%c%c%c%c\n' % (self.state['lub'], self.state['luf'],
            self.state['ful'], self.state['fur'], self.state['ruf'],
            self.state['rub'], self.state['bur'], self.state['bul'])
        result += '%c%c%c%c%c%c%c%c\n' % (self.state['ldb'], self.state['ldf'],
            self.state['fdl'], self.state['fdr'], self.state['rdf'],
            self.state['rdb'], self.state['bdr'], self.state['bdl'])
        result += '  %c%c\n' % (self.state['dfl'], self.state['dfr'])
        result += '  %c%c\n' % (self.state['dbl'], self.state['dbr'])
        return result

if __name__ == '__main__':
    init = MagicCube2x2('Gabc-Bdef-Yghi-Wjkl-Omno-Rpqr')
    print(init.displayStr())
    rotated = copy.copy(init)
    print('B')
    rotated.rotate('B')
    print(rotated.displayStr())
    # print(foo001.displayStr())
    # foo001.rotate('L')
    # foo001.rotate('R')
    # foo001.rotate('U')
    # foo001.rotate('D')
    # foo001.rotate('F')
    # foo001.rotate('B')
    # print(foo001.displayStr())
