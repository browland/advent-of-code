#|
This is a weird implementation as it's written for a Lisp compiler/interpreter in its early stages.  So I need to work
around some limitations.
|#

(defvar *lines* '())

(with-open-file (infile "input.txt")
  (do ((line nil line) (done nil done))
    ((eq done t) *lines*)
    (setq line (read-line infile nil))
    (if (eq line nil) (setq done t) (push line *lines*))))

(defvar *reversedLines* (reverse *lines*))
(defvar *numbers* (mapcar #'parse-integer *reversedLines*))

; a-list for number to count of occurrences
(defvar *numberToCount* '())
(defvar loopCount 0)

(dolist (num *numbers* nil)
  (let ((entry (assoc num *numberToCount*)))
    (cond
      ((eq nil entry)
        (let ((newEntry (cons num 1)))
          (push newEntry *numberToCount*)))
      (t
        (let ((currCount (cdr entry)))
          (rplacd entry (+ currCount 1))
          (format t "after updating entry ~S" entry))))))

;; have to declare as global as lambda captures don't get updated yet!
(defvar *lowestEntry* nil)
(defvar *lowestEntries* '())

(defun lowestCountEntry ()
  (dolist (entry *numberToCount* nil)
    (cond
      ((eq entry (assoc (car entry) *lowestEntries*))
        (format t "Skipping entry ~S as it was already the lowest before" entry))
      ((eq *lowestEntry* nil)
        (format t "first time, entry: ~S" entry) (setq *lowestEntry* entry))
      ((< (cdr entry) (cdr *lowestEntry*))
        (format t "updating lowest entry to: ~S" entry) (setq *lowestEntry* entry))
      (t t))))

; Yes this approach is bad ... we need to add sorting and removal functions, but for now this works.

(lowestCountEntry)
*lowestEntry*
(push *lowestEntry* *lowestEntries*)
*lowestEntries*

(setq *lowestEntry* nil)

(lowestCountEntry)
*lowestEntry*
(push *lowestEntry* *lowestEntries*)
*lowestEntries*

(setq *lowestEntry* nil)

(lowestCountEntry)
*lowestEntry*
(push *lowestEntry* *lowestEntries*)
*lowestEntries*

; Numbers with lowest entries, with counts:
; (we also still need to implement multiply function)
