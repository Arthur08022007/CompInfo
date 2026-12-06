# Complexité de get_at: O(log(h))
# Compléter les "..." ci-dessous avec la complexité de get_at en fonction du
# nombre h de versions enregistrées pour la clé demandée.

# Complexité de diff: O(d*log(h))
# Compléter les "..." ci-dessous avec la complexité de diff(v1, v2) en fonction
# de d = v2 - v1, du nombre k de clés distinctes et du nombre maximal h de
# versions enregistrées pour une clé.

# Complexité de rollback: O(n-v)
# Compléter les "..." ci-dessous avec la complexité de rollback(v) en fonction
# de la version courante n et de la version v demandée.

# Valeur spéciale enregistrée dans l'historique lorsqu'une clé est supprimée.
class _Deleted:
    def __repr__(self):
        return "DELETED"

DELETED = _Deleted()


class VersionedDict:
    def __init__(self):
        self.version = 0     # numéro de la version courante
        self.history = {}    # Dictionaire de paires (clé, liste de (version, valeur))
        self.log = []        # log[i] = clé modifiée pour passer à la version i+1
        self.size = 0        # nombre de clés présentes dans la version courante

    def _record(self, key, value):
        # Enregistre une modification de key et crée une nouvelle version
        self.version += 1
        if key not in self.history:
            self.history[key] = []
        self.history[key].append((self.version, value))
        self.log.append(key)

    def __contains__(self, key):
        return key in self.history and self.history[key][-1][1] is not DELETED

    def __getitem__(self, key):
        if key not in self:
            raise KeyError(key)
        return self.history[key][-1][1]

    def __setitem__(self, key, value):
        if key not in self:
            self.size += 1
        self._record(key, value)

    def __delitem__(self, key):
        if key not in self:
            raise KeyError(key)
        self.size -= 1
        self._record(key, DELETED)

    def __len__(self):
        return self.size

    def todict(self):
        return {key: h[-1][1] for (key, h) in self.history.items()
                if h[-1][1] is not DELETED}

    def __str__(self):
        return "v{}: {}".format(self.version, self.todict())

    def get_at(self, key, v):

        if not (0 <= v <= self.version): #Test commentaire / vérif de la version donnée
            raise ValueError
        if key not in self.history or v==0: #Erreur si clée inconnue
            raise KeyError(key)
        if self.history[key][0][0] > v:
            raise KeyError(key)

        left=0
        right=len(self.history[key])
        while(left+1< right):
            milieu=left+(right-left)//2
            if(self.history[key][milieu][0]<=v):
                left=milieu
            else:
                right=milieu
        if (self.history[key][left][1] is DELETED):
            raise KeyError(key)
        return self.history[key][left][1]

    def diff(self, v1, v2):
        if not (0 <= v1 <= v2 <= self.version):
            raise ValueError
        result={}

        candidate_keys = set(self.log[v1:v2])

        for key in candidate_keys:
            try:
                val1 = self.get_at(key, v1)
            except KeyError:
                val1 = DELETED
            try:    
                val2 = self.get_at(key, v2)
            except KeyError:
                val2 = DELETED
            if val1 != val2:
                result[key] = (val1,val2)

        return result

    

    def rollback(self, v):
        if not (0<=v<=self.version):
            raise ValueError

        for i in range(self.version - 1, v-1, -1):
            key= self.log[i]
            removed_val=self.history[key].pop()[1]

            if not self.history[key]:
                del self.history[key]
                if removed_val is not DELETED:
                    self.size -= 1
            else:
                prev_val=self.history[key][-1][1]
                if removed_val is DELETED and prev_val is not DELETED:
                    self.size += 1
                elif removed_val is not DELETED and prev_val is DELETED:
                    self.size-=1
        
        del self.log[v:]
        self.version=v


if __name__ == "__main__":

    d = VersionedDict()
    d["a"] = 1          # version 1
    d["b"] = 2          # version 2
    d["a"] = 3          # version 3
    del d["b"]          # version 4
    d["c"] = 4          # version 5
    d["a"] = 1          # version 6

    # La réponse attendue est en commentaire

    print(d)                                # v6: {'a': 1, 'c': 4}
    print(d.history)
    print(d.log)
    print("len:", len(d))                   # 2

    print("a in v2:", d.get_at("a", 2))        # 1
    print("a in v5:", d.get_at("a", 5))        # 3
    print("b in v3:", d.get_at("b", 3))        # 2
    try:
        d.get_at("b", 4)
    except KeyError:
        print("b missing in v4")             # b missing in v4

    print("diff(2, 6):", d.diff(2, 6))      # {'b': (2, DELETED), 'c': (DELETED, 4)}
    print("diff(0, 1):", d.diff(0, 1))      # {'a': (DELETED, 1)}

    d.rollback(3)
    print(d)                                # v3: {'a': 3, 'b': 2}
    print("len:", len(d))                   # 2
    d["d"] = 5
    print(d)                                # v4: {'a': 3, 'b': 2, 'd': 5}
