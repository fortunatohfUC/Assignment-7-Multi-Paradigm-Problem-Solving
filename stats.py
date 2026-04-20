"""
stats.py - Basic Statistics Calculator (Object-Oriented Approach)

Calculates mean, median, and mode for a list of integers.
Demonstrates OOP in Python with encapsulated methods inside a class.
"""


class StatisticsCalculator:
    """Encapsulates statistical calculations on a list of integers."""

    def __init__(self, data: list[int]):
        """Initialize with a list of integers."""
        if not data:
            raise ValueError("Data list must not be empty.")
        self._data = list(data)          # store a defensive copy

    @property
    def data(self) -> list[int]:
        """Return a copy of the stored data."""
        return list(self._data)

    # ------------------------------------------------------------------ #
    #  Mean                                                               #
    # ------------------------------------------------------------------ #
    def calculate_mean(self) -> float:
        """Return the arithmetic mean of the dataset."""
        return sum(self._data) / len(self._data)

    # ------------------------------------------------------------------ #
    #  Median                                                             #
    # ------------------------------------------------------------------ #
    def calculate_median(self) -> float:
        """Return the median of the dataset."""
        sorted_data = sorted(self._data)
        n = len(sorted_data)
        mid = n // 2
        if n % 2 == 0:
            return (sorted_data[mid - 1] + sorted_data[mid]) / 2.0
        return float(sorted_data[mid])

    # ------------------------------------------------------------------ #
    #  Mode                                                               #
    # ------------------------------------------------------------------ #
    def calculate_mode(self) -> tuple[list[int], int]:
        """
        Return a tuple of (modes, frequency).
        modes is a sorted list of the most frequently occurring integers.
        """
        freq: dict[int, int] = {}
        for value in self._data:
            freq[value] = freq.get(value, 0) + 1

        max_freq = max(freq.values())
        modes = sorted(k for k, v in freq.items() if v == max_freq)
        return modes, max_freq

    # ------------------------------------------------------------------ #
    #  Display                                                            #
    # ------------------------------------------------------------------ #
    def display_results(self) -> None:
        """Print all statistics for the dataset."""
        print(f"Dataset: {self._data}\n")
        print(f"Mean:    {self.calculate_mean():.2f}")
        print(f"Median:  {self.calculate_median():.2f}")
        modes, freq = self.calculate_mode()
        mode_str = ", ".join(str(m) for m in modes)
        print(f"Mode:    {mode_str} (frequency: {freq})")


# -------------------------------------------------------------------- #
#  Main                                                                 #
# -------------------------------------------------------------------- #
if __name__ == "__main__":
    print("===========================================")
    print("   Statistics Calculator (Python - OOP)")
    print("===========================================\n")

    calc1 = StatisticsCalculator([4, 7, 2, 7, 1, 3, 4, 7, 5, 4])
    calc1.display_results()

    print("\n--- Additional test with even-length dataset ---\n")

    calc2 = StatisticsCalculator([10, 20, 30, 40, 50, 60])
    calc2.display_results()
